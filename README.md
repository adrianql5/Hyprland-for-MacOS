# macOS tiling estilo Hyprland con XaneWM

Tras mucho tiempo usando Debian con Hyprland, acabé comprando un MacBook por mi descontento con el hardware y la calidad de mi antiguo portátil. También influyó la integración del MacBook con el iPad y el iPhone. Aun así, venía muy acostumbrado al flujo de Hyprland (con los dotfiles de [JaKooLit](https://github.com/JaKooLit/Hyprland-Dots)) y echaba en falta algo parecido en macOS, así que intenté recrearlo con las herramientas disponibles, aunque con limitaciones inevitables. Lo que sigo echando de menos de Linux es la libertad para ampliar componentes y decidir hasta dónde modificar el sistema, algo que en el ecosistema de Apple está mucho más cerrado.

El gestor de ventanas es [XaneWM](https://github.com/jrrome/xane): un compositor de mosaico al estilo Wayland, nativo en Swift, que funciona con SIP activado. Sustituye a la combinación anterior de yabai + skhd + AutoRaise (sigue en el historial de git, commit `c374297`).

## Limitaciones frente a Hyprland

macOS no deja reemplazar su compositor. XaneWM aplica los principios de Wayland por encima de la API de Accesibilidad, pero hay cosas que no se pueden hacer con SIP activado:

- No hay blur, sombras, esquinas, opacidad ni animaciones de ventana propias. El borde de la ventana activa si lo dibuja XaneWM.
- Los escritorios no son workspaces de Hyprland. Son Spaces de macOS, con sus reglas y su transicion, que anima el Dock y no se puede quitar.
- Mover una ventana a otro escritorio es un apano: XaneWM la sujeta por la barra de titulo mientras cambia de escritorio, y el puntero salta medio segundo. Una ventana sin barra de titulo (o con una propia) puede quedarse atras. Siempre la sigue: no existe mover sin seguir.
- La pantalla completa nativa de macOS saca la ventana del mosaico; `SUPER + F` es la pantalla completa del compositor.
- Con Stage Manager activo, el mosaico se pausa.
- Los atajos (Carbon) no funcionan mientras otra app usa entrada segura (campos de contrasena).

## El modificador: SUPER sin robarle teclas a Option

Esta es la decision de diseño mas importante de la configuracion.

En un teclado **Spanish - ISO**, `Option` es la tecla AltGr: es la que escribe `|` `@` `#` `[` `]` `{` `}` `\` `~` `€`. Usarla como modificador de un window manager es insostenible, porque cada bind nuevo mata un caracter en silencio. Ejemplos reales que sufrio esta configuracion:

- Asignar `Option + 1..9` a los escritorios en Mission Control dejaba sin `|`, `@` y `#`.
- Un bind sobre `Option` + la tecla `+` para redimensionar dejaba sin `]`.

Hyprland usa `SUPER` precisamente porque es una tecla que no escribe nada. La solucion es replicar eso: **la Option izquierda se convierte en `Ctrl+Option+Cmd` mediante Karabiner** y pasa a ser el `SUPER` de esta configuracion, en el mismo sitio que la tecla Windows de un PC. Deja de funcionar como Option: esa funcion pasa a Caps Lock, y la Option derecha sigue siendo Option, como la AltGr de un PC.

`SUPER` es la capa del gestor de ventanas y `Cmd` sigue siendo la de cada app (Brave, Obsidian...), igual que en Linux `SUPER` es del compositor y `Ctrl` de las apps.

| Capa | Combinacion real | Equivalente Hyprland |
| --- | --- | --- |
| `SUPER` | Option izquierda (`Ctrl+Option+Cmd`) | `SUPER` |
| `SUPER + Shift` | Option izquierda + Shift | `SUPER SHIFT` |
| Capa secundaria | `Ctrl + Option` fisico | binds sueltos |

`Ctrl + Option` sin `Cmd` no produce ningun caracter en ningun layout, asi que es terreno seguro.

> **REGLA DE ORO:** en `xanewm/config` no se usa nunca `alt+X` ni `alt+shift+X`. Esa capa pertenece al teclado. Si añades un bind ahi, romperas un simbolo.

Caps Lock hace de Option (para escribir simbolos con la mano izquierda) y, pulsada sola, emite `Escape`, que va muy bien para Neovim.

Al dejar de ser Option, la Option izquierda ya no sirve para escribir simbolos ni para `Option + flechas` (saltar palabras). Para eso estan Caps Lock y la Option derecha.

## Archivos

| Ruta | Uso |
| --- | --- |
| `xanewm/config` | Gaps, borde, layout, reglas de ventana y todos los atajos de XaneWM |
| `karabiner/karabiner.json` | Option izquierda a `Ctrl+Option+Cmd` (SUPER); Caps Lock a Option, y `Escape` al pulsarla sola |
| `bin/close-focused` | `SUPER + Q`: cierra la ventana entera y, si era la ultima, sale de la app. `--quit` sale de la app |
| `bin/menukey.c` | Pulsa por Accesibilidad la opcion de menu de una app que tiene asignado `Cmd + <letra>` |
| `bin/xane-layout-toggle` | `SUPER + T`: alterna dwindle y master, como `ChangeLayout.sh` de JaKooLit |
| `bin/media-control.c` | Fuente del helper de controles multimedia y volumen |
| `ghostty/config.ghostty` | Tema, fuente y atajos de Ghostty |
| `gh/config.yml` | Config basica de GitHub CLI sin credenciales |
| `nvim/` | Configuracion modular de Neovim con tema, plugins y cheatsheet |

## Requisitos

- macOS 13 o posterior, con varios Spaces creados en Mission Control.
- Xcode o sus Command Line Tools (Swift 5.9+) para compilar XaneWM y los helpers de `bin/`.
- `karabiner-elements` y `jq` (`brew install jq`).
- Neovim `>= 0.11` para la configuracion de `nvim/`.

## Instalacion

XaneWM se compila desde su codigo (en este Mac vive en `~/Proyectos/GeneralProjects/xane`):

```sh
git clone https://github.com/jrrome/xane.git && cd xane
make autostart    # compila, instala en ~/Applications y arranca al iniciar sesion
```

`make` firma con el primer certificado "Apple Development" del llavero. Importa: macOS ata el permiso de Accesibilidad a la firma, y con firma ad hoc cada recompilacion parece otra app y el permiso se pierde aunque el interruptor siga activado.

Los helpers de `bin/`, desde este directorio:

```sh
cc -O2 bin/media-control.c -framework CoreFoundation -framework CoreAudio -framework AudioToolbox -o bin/media-control
cc -O2 bin/menukey.c -framework ApplicationServices -o bin/menukey
chmod +x bin/close-focused bin/xane-layout-toggle
```

XaneWM lee `~/.config/xanewm/config` directamente. Para recargar despues de editar: `Ctrl + Option + R` o `xanectl reload`.

## Configurar Karabiner

```sh
brew install --cask karabiner-elements
```

Al abrirlo por primera vez hay que aprobar la extension de sistema en `Ajustes del Sistema > General > Inicio de sesion y extensiones` y conceder `Monitorizacion de entrada`.

Karabiner lee `~/.config/karabiner/karabiner.json` directamente, asi que el fichero del repo ya queda activo sin enlaces adicionales.

> **Importante con teclado ISO:** en `Karabiner > Virtual Keyboard`, deja *keyboard type* en **ISO**. Por defecto usa ANSI, y eso desplaza las teclas `<>` y `º` en teclados españoles. El fichero del repo ya trae `"keyboard_type_v2": "iso"`.

## Configurar cambio de escritorio

El cambio directo de escritorio lo gestiona macOS: `SUPER + 1..9` es su atajo "Cambiar al escritorio N", y XaneWM pulsa esos mismos atajos cuando cambia de escritorio o lleva una ventana a otro. Por eso `SUPER + 1..9` no aparece en `xanewm/config`: si lo definieras ahi, ganaria macOS igual.

1. Crea los escritorios que quieras usar en Mission Control.
2. Ve a `Ajustes del Sistema > Escritorio y Dock > Mission Control`.
3. Desactiva `Reorganizar Spaces automaticamente segun el uso mas reciente`.
4. Ve a `Ajustes del Sistema > Teclado > Funciones rapidas de teclado > Mission Control`.
5. Activa `Cambiar al escritorio 1`, `Cambiar al escritorio 2`, etc.
6. Asigna `Ctrl + Option + Cmd + 1..9` a cada escritorio.

O directamente por linea de comandos:

```sh
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 118 '{ enabled = 1; value = { parameters = (49, 18, 1835008); type = standard; }; }'
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 119 '{ enabled = 1; value = { parameters = (50, 19, 1835008); type = standard; }; }'
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 120 '{ enabled = 1; value = { parameters = (51, 20, 1835008); type = standard; }; }'
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 121 '{ enabled = 1; value = { parameters = (52, 21, 1835008); type = standard; }; }'
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 122 '{ enabled = 1; value = { parameters = (53, 23, 1835008); type = standard; }; }'
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 123 '{ enabled = 1; value = { parameters = (54, 22, 1835008); type = standard; }; }'
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 124 '{ enabled = 1; value = { parameters = (55, 26, 1835008); type = standard; }; }'
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 125 '{ enabled = 1; value = { parameters = (56, 28, 1835008); type = standard; }; }'
defaults write com.apple.symbolichotkeys AppleSymbolicHotKeys -dict-add 126 '{ enabled = 1; value = { parameters = (57, 25, 1835008); type = standard; }; }'
killall cfprefsd
killall Dock
```

`1835008` es la mascara de `Ctrl + Option + Cmd`. **No uses `524288`** (Option a secas): esa es justamente la asignacion que rompia `|`, `@` y `#`.

## Aspecto y comportamiento

Calcado de JaKooLit donde macOS lo permite:

| Ajuste | Valor | Equivalente Hyprland |
| --- | --- | --- |
| `gap-inner` / `gap-outer` | 4 / 4 | `gaps_in = 2` (por lado) / `gaps_out = 4` |
| `border-width` | 2 | `border_size = 2` |
| `border-color` | `#8AADF4` | `col.active_border` (en JaKooLit sale de wallust) |
| `default-layout` | `dwindle` | layout por defecto |
| `main-ratio` | 0.55 | `mfact` del layout master |
| `attach` | `after-focused` | dwindle parte la ventana enfocada |
| `focus-follows-mouse` | on, sin retardo | `follow_mouse = 1` |
| `mouse-follows-focus` | on | `cursor:no_warps = false` |

Reglas: flotan la Calculadora, Ajustes del Sistema, Finder, Spotify, Picture in Picture y las utilidades del sistema; los dialogos flotan solos. Al flotar, la ventana se centra.

Layouts: `dwindle` (BSP que parte siempre el lado largo), `tile` (master + pila), `columns`, `rows`, `grid` y `monocle`. Las proporciones se guardan por pantalla, layout y numero de ventanas.

## Atajos

`SUPER` es la Option izquierda.

### Ventanas

| Atajo | Accion |
| --- | --- |
| `SUPER + H/J/K/L` o flechas | Enfocar ventana izquierda/abajo/arriba/derecha |
| `SUPER + Shift + H/J/K/L` | Intercambiar ventana con la de esa direccion |
| `SUPER + Shift + flechas` | Redimensionar (`resizeactive` de JaKooLit) |
| `Ctrl + Option + H/J/K/L` | Redimensionar: estrechar / alargar / acortar / ensanchar |
| `SUPER + Q` | `killactive`: cierra la ventana entera con sus pestanas; si era la ultima de la app, sale de ella. Las pestanas se cierran con `Cmd + W` |
| `SUPER + Shift + Q` | Salir de la app entera (`Cmd + Q`, respeta los avisos de guardado) |
| `SUPER + F` o `SUPER + Shift + F` | Pantalla completa del compositor |
| `SUPER + Space` o `SUPER + V` | Alternar flotante; al flotar se centra |

Con el raton: la ventana bajo el puntero recibe el foco al entrar. Arrastrar una ventana sobre otra las intercambia; arrastrar un borde cambia la proporcion.

### Layouts

| Atajo | Accion |
| --- | --- |
| `SUPER + T` | Alternar dwindle / master |
| `SUPER + Shift + T` | Siguiente layout (dwindle, tile, columns, rows, grid, monocle) |
| `SUPER + I` / `SUPER + Shift + I` | Una ventana master mas / menos (`addmaster` / `removemaster`) |
| `SUPER + Shift + Return` | La ventana pasa a ser la master (`swapwithmaster`) |
| `SUPER + Shift + R` | Rotar la orientacion del master |
| `SUPER + Shift + E` | Restablecer proporciones |

### Escritorios

| Atajo | Accion |
| --- | --- |
| `SUPER + 1..9` | Cambiar al escritorio 1..9, gestionado por macOS |
| `SUPER + Tab` / `SUPER + Shift + Tab` | Escritorio siguiente / anterior |
| `Ctrl + Option + Tab` | Volver al escritorio anterior |
| `SUPER + Shift + 1..9` | Llevar la ventana al escritorio 1..9 (y seguirla) |
| `SUPER + Shift + ,` / `.` | Llevar la ventana al escritorio anterior / siguiente |

Los nombres de tecla de `xanewm/config` son posiciones fisicas ANSI. En Spanish ISO las letras, los numeros, `,` y `.` caen en su sitio; `+` y `-` se escriben por keycode (`0x1e` y `0x2c`).

### Apps, capturas y media

| Atajo | Accion |
| --- | --- |
| `SUPER + Return` | Nueva ventana de Ghostty |
| `SUPER + E` | Finder en la carpeta personal |
| `SUPER + C` / `SUPER + Shift + C` | Captura de seleccion / pantalla completa al portapapeles |
| `SUPER + P` / `N` / `B` | Play-pause / siguiente / anterior |
| `SUPER + M` | Silenciar/restaurar volumen |
| `SUPER + +` / `SUPER + -` | Subir / bajar volumen |

### XaneWM

| Atajo | Accion |
| --- | --- |
| `Ctrl + Option + R` | Recargar la config |
| `Ctrl + Option + Shift + R` | Recolocar todas las ventanas |
| `Ctrl + Option + Shift + P` | Pausar / reanudar el mosaico |

## Por que `SUPER + Q` no simula `Cmd + W`

Cuando se dispara el atajo, la Option izquierda aun esta pulsada, y para macOS eso es `Ctrl+Option+Cmd`. Una pulsacion sintetica de `Cmd + W` sale mezclada con esos modificadores y la app no la reconoce. Por eso:

- La ventana se cierra con `xanectl close`, que pulsa su boton rojo.
- Salir de la app se hace con `bin/menukey`, que pulsa por Accesibilidad la opcion de menu que la app tiene en `Cmd + Q` ("Salir de..."). Como es la propia opcion del menu, respeta los avisos de guardado.

`close-focused` sale de la app al cerrar su ultima ventana (si no, Telegram, WhatsApp o Spotify parecen ocultarse y siguen abiertas). Finder nunca se cierra: macOS no lo permite. Tiene un antirrebote de 300 ms para que mantener el atajo no cierre ventanas en cadena.

## Ghostty translucido

Ghostty es translucido para que se vean los cuadros del fondo de pantalla (`~/Desktop/Wallpapers`, que rota). La config no es a ojo: se calibro midiendo contraste WCAG sobre los 74 cuadros, simulando lo que hace Ghostty (escritorio desenfocado detras, color de fondo con opacidad encima, texto opaco).

| Ajuste | Valor | Por que |
| --- | --- | --- |
| Tema | Kanagawa Dragon ajustado | Paleta apagada y terrosa; es la unica de las probadas cuyo color 8 (autosugerencias de zsh) sigue legible sobre cuadros claros |
| `background` | `#0b0a09` | Tinte casi negro. Cuanto mas oscuro, mas contraste queda cuando el cuadro detras es claro |
| `foreground`, `palette = 1` | un punto mas claros que el tema | Recuperan el contraste que se pierde por la translucidez |
| `background-opacity` | `0.72` | Mas cuadro que el optimo de lectura (0.78) sin bajar de 6:1 en el texto |
| `background-blur` | `20` | Estetico. El contraste apenas depende del blur (nubes y nieve son zonas grandes), pero por debajo de ~10 los bordes del cuadro compiten con las letras |

Resultados a 0.72, en el peor 5% de los cuadros: texto 6.0:1, autosugerencias 3.7:1, acento mas flojo 2.8:1, comentarios de Neovim 3.2:1.

Referencias medidas: `0.78` es la mas baja con el texto por encima de 7:1 (lectura comoda); `0.70` es el suelo razonable (texto 5.6:1, comentarios 3.0:1). Por debajo, los comentarios y el verde se apagan sobre las escenas claras.

**Cambiar la opacidad exige cerrar Ghostty del todo** (`Cmd + Q`) y volver a abrirlo. `Cmd + Shift + R` recarga colores, pero no la opacidad.

Neovim arranca con fondo transparente (`vim.g.adrian_transparent = true` en `nvim/lua/adrian/core/options.lua`); si pintara su propio fondo, taparia el cuadro. En ese modo los numeros de linea pasan de `surface1` a `overlay1`, porque el gris por defecto desaparece sobre cuadros claros. `<leader>ut` alterna la transparencia en caliente.

## Permisos

En `Ajustes del Sistema > Privacidad y seguridad`:

- `Accesibilidad`: activa `XaneWM`. Los helpers que lanza (`menukey`, `media-control`) heredan su permiso.
- `Monitorizacion de entrada`: obligatoria para `karabiner-elements`.
- `Inicio de sesion y extensiones`: aprueba la extension de sistema de Karabiner.

No hace falta desactivar SIP ni dar Acceso total al disco.

## Subir a GitHub

El repositorio ignora `gh/hosts.yml` porque GitHub CLI puede guardar ahi `oauth_token`. Tambien ignora los binarios `bin/media-control` y `bin/menukey`, que se generan desde sus `.c`, y `karabiner/automatic_backups/`, que Karabiner regenera en cada cambio desde su interfaz.

La configuracion de Neovim vive en `nvim/`. Si se genera `nvim/lazy-lock.json`, conviene subirlo para fijar versiones reproducibles de plugins. El estado local de Neovim vive fuera del repo, normalmente en `~/.local/share/nvim`, `~/.local/state/nvim` y `~/.cache/nvim`.

## Diagnostico

```sh
xanectl query state -p        # opciones en vigor
xanectl query windows | jq    # ventanas gestionadas
xanectl query bindings | jq   # atajos cargados
xanectl subscribe             # eventos en directo
log stream --level debug --predicate 'subsystem == "dev.xanewm"'
```

Los errores de la config y los atajos que pisan uno de macOS salen en el menu de XaneWM (icono de la barra de menus).

Para comprobar que ningun atajo pisa un simbolo:

```sh
grep -nE '^\s*bind (shift\+)?alt\+' xanewm/config
```

Ese comando no debe devolver nada. Si devuelve algo, ese bind esta matando un caracter.

Problemas comunes:

- Si `SUPER + Return` abre dos terminales, falta `window-save-state = never` en `ghostty/config.ghostty`. Cada atajo lanza un proceso de Ghostty nuevo, y con la restauracion activa ese proceso reabria una ventana guardada ademas de la inicial.
- Si los atajos dejan de responder tras recompilar XaneWM, macOS ha perdido el permiso de Accesibilidad: quitalo de la lista y vuelve a anadirlo, y compila con un certificado Apple Development.
- Si `Option + 1/2/3` no escribe `|`, `@` o `#`, es que Mission Control tiene los escritorios asignados a `Option` a secas. Reasignalos a `Ctrl + Option + Cmd`.
- Si `<` y `>` o `º` salen cambiados, revisa que Karabiner tenga el *keyboard type* en ISO.
- Si la Option izquierda no actua como SUPER, revisa `Monitorizacion de entrada` y la extension de sistema de Karabiner.
- Si `SUPER + 1..9` no cambia de escritorio, revisa que existan esos Spaces y que el shortcut este activado.
- Si una ventana no se mueve a otro escritorio, comprueba que tenga barra de titulo visible y que nada la tape.
