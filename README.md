# macOS tiling con yabai + skhd

Tras mucho tiempo usando Debian con Hyprland, acabé comprando un MacBook por mi descontento con el hardware y la calidad de mi antiguo portátil. También influyó la integración del MacBook con el iPad y el iPhone. Aun así, venía muy acostumbrado al flujo de Hyprland y echaba en falta algo parecido en macOS, así que intenté recrearlo con las herramientas disponibles, aunque con limitaciones inevitables. Lo que sigo echando de menos de Linux es la libertad para ampliar componentes y decidir hasta dónde modificar el sistema, algo que en el ecosistema de Apple está mucho más cerrado.

## Limitaciones frente a Hyprland

Esta configuracion no convierte macOS en un entorno tipo Hyprland ni reemplaza su window manager. Usa `yabai` y `skhd` para acercar algunos flujos de tiling y atajos, pero sigue limitada por las APIs, permisos y decisiones internas de macOS.

- No hay control real del compositor: macOS sigue gestionando Mission Control, Spaces, animaciones del sistema, pantalla completa nativa y muchas decisiones de foco.
- Los escritorios no son workspaces de Hyprland. Son Spaces de macOS, con sus reglas, transiciones y limitaciones.
- Algunas funciones avanzadas de `yabai`, como animaciones de frame y ciertos controles de ventana, requieren scripting-addition y SIP parcialmente desactivado.
- Sin scripting-addition, yabai **no puede mover ni redimensionar ventanas que esten en un Space no visible**. Las reglas con `grid` solo surten efecto en el escritorio actual.
- Algunas apps de macOS pueden ignorar o limitar acciones como cerrar, enfocar, mover, redimensionar o tilear ventanas.
- No hay equivalencia directa con reglas de Hyprland para monitores, layer-shell, decoraciones, blur, input, gestures, portals o binds complejos.
- `skhd` captura atajos globales, pero no tiene el mismo contexto ni la misma integracion que los binds nativos de Hyprland.
- El comportamiento puede cambiar entre versiones de macOS, `yabai` y `skhd`.

## El modificador: SUPER sin robarle teclas a Option

Esta es la decision de diseño mas importante de la configuracion.

En un teclado **Spanish - ISO**, `Option` es la tecla AltGr: es la que escribe `|` `@` `#` `[` `]` `{` `}` `\` `~` `€`. Usarla como modificador de un window manager es insostenible, porque cada bind nuevo mata un caracter en silencio. Ejemplos reales que sufrio esta configuracion:

- Asignar `Option + 1..9` a los escritorios en Mission Control dejaba sin `|`, `@` y `#`.
- El bind `alt - 0x1E` para redimensionar dejaba sin `]`, porque `]` es `Option` + la tecla `+`.

Hyprland usa `SUPER` precisamente porque es una tecla que no escribe nada. La solucion es replicar eso: **la Option izquierda se convierte en `Ctrl+Option+Cmd` mediante Karabiner** y pasa a ser el `SUPER` de esta configuracion, en el mismo sitio que la tecla Windows de un PC. Deja de funcionar como Option: esa funcion pasa a Caps Lock, y la Option derecha sigue siendo Option, como la AltGr de un PC.

| Capa | Combinacion real | Equivalente Hyprland |
| --- | --- | --- |
| `SUPER` | Option izquierda (`Ctrl+Option+Cmd`) | `SUPER` |
| `SUPER + Shift` | Option izquierda + Shift | `SUPER SHIFT` |
| Capa secundaria | `Ctrl + Option` fisico | binds sueltos |
| Modo resize | modo de `skhd` | `submap = resize` |

`Ctrl + Option` sin `Cmd` no produce ningun caracter en ningun layout, asi que es terreno seguro para media, capturas y control de servicios.

> **REGLA DE ORO:** en `skhd/skhdrc` no se usa nunca `alt - X` ni `shift + alt - X`. Esa capa pertenece al teclado. Si añades un bind ahi, romperas un simbolo.

Caps Lock hace de Option (para escribir simbolos con la mano izquierda) y, pulsada sola, emite `Escape`, que va muy bien para Neovim.

Al dejar de ser Option, la Option izquierda ya no sirve para escribir simbolos ni para `Option + flechas` (saltar palabras). Para eso estan Caps Lock y la Option derecha.

## Archivos

| Ruta | Uso |
| --- | --- |
| `karabiner/karabiner.json` | Option izquierda a `Ctrl+Option+Cmd` (SUPER); Caps Lock a Option, y `Escape` al pulsarla sola |
| `yabai/yabairc` | Layout, gaps, reglas, opacidad y animaciones de yabai |
| `skhd/skhdrc` | Atajos de teclado |
| `bin/move-window-to-space` | Mueve la ventana enfocada a otro escritorio, con antirrebote |
| `bin/focus-space-native` | Helper para cambiar de escritorio con la transicion nativa |
| `bin/close-focused` | Cierra lo enfocado: `Cmd + W`, o `Cmd + Q` si es la ultima ventana. Con antirrebote |
| `bin/bring-app-here` | Traer al escritorio actual la app activada. Desactivado: movia ventanas solas |
| `bin/yabai-heal` | Reinicia yabai si una ventana pierde el acceso de accesibilidad y queda fuera del mosaico |
| `bin/kill-focused-window-app` | Mata la app enfocada. Ya no tiene atajo; se conserva por si hace falta |
| `bin/media-control.c` | Fuente del helper de controles multimedia y volumen |
| `AutoRaise/config` | Config opcional de AutoRaise |
| `ghostty/config.ghostty` | Tema, fuente y atajos de Ghostty |
| `gh/config.yml` | Config basica de GitHub CLI sin credenciales |
| `nvim/` | Configuracion modular de Neovim con tema, plugins y cheatsheet |

## Requisitos

- macOS con varios Spaces creados en Mission Control.
- `yabai`, `skhd` y `karabiner-elements` instalados.
- Xcode Command Line Tools para compilar `bin/media-control`.
- Neovim `>= 0.11` para la configuracion de `nvim/`.
- Permisos de Accesibilidad para `yabai` y `skhd`.
- Permiso de Automatizacion/Accesibilidad para `osascript`/`System Events` si macOS lo pide.
- Permiso de Grabacion de pantalla para `yabai` si quieres usar animaciones de frame.
- Scripting-addition de yabai y SIP parcialmente desactivado si quieres animaciones, opacidad y control fiable de Spaces.

Sin scripting-addition/SIP parcial, el tiling y los atajos funcionan, pero yabai ignora las animaciones y no puede tocar ventanas fuera del escritorio visible.

## Subir a GitHub

El repositorio ignora `gh/hosts.yml` porque GitHub CLI puede guardar ahi `oauth_token`. Tambien ignora `bin/media-control`, que es un binario generado localmente desde `bin/media-control.c`, y `karabiner/automatic_backups/`, que Karabiner regenera en cada cambio desde su interfaz.

La configuracion de Neovim vive en `nvim/`. Si se genera `nvim/lazy-lock.json`, conviene subirlo para fijar versiones reproducibles de plugins. El estado local de Neovim vive fuera del repo, normalmente en `~/.local/share/nvim`, `~/.local/state/nvim` y `~/.cache/nvim`.

Esta configuracion usa rutas absolutas bajo `/Users/adrianql5/.config`. Si la clonas en otro usuario o ruta, cambia esas rutas en `skhd/skhdrc`.

## Instalacion rapida

Desde este directorio:

```sh
cc bin/media-control.c -framework CoreFoundation -framework CoreAudio -framework AudioToolbox -o bin/media-control
chmod +x ~/.config/yabai/yabairc
chmod +x ~/.config/bin/focus-space-native
chmod +x ~/.config/bin/kill-focused-window-app
chmod +x ~/.config/bin/media-control
yabai --install-service
skhd --install-service
yabai --start-service
skhd --start-service
```

Para recargar despues de editar:

```sh
yabai --restart-service
skhd --restart-service
```

Tambien hay atajos para recargar:

| Atajo | Accion |
| --- | --- |
| `Ctrl + Option + R` | Reiniciar yabai |
| `Ctrl + Option + S` | Reiniciar skhd |

## Configurar Karabiner

```sh
brew install --cask karabiner-elements
```

Al abrirlo por primera vez hay que aprobar la extension de sistema en `Ajustes del Sistema > General > Inicio de sesion y extensiones` y conceder `Monitorizacion de entrada`.

Karabiner lee `~/.config/karabiner/karabiner.json` directamente, asi que el fichero del repo ya queda activo sin enlaces adicionales.

> **Importante con teclado ISO:** en `Karabiner > Virtual Keyboard`, deja *keyboard type* en **ISO**. Por defecto usa ANSI, y eso desplaza las teclas `<>` y `º` en teclados españoles. El fichero del repo ya trae `"keyboard_type_v2": "iso"`.

## Configurar cambio de escritorio

El cambio directo de escritorio lo gestiona macOS, no `skhd`. Es mas limpio y conserva la transicion nativa de Spaces. El modificador es `Ctrl + Option + Cmd`, que es exactamente lo que emite la Option izquierda, asi que en la practica se usa como `SUPER + 1..9`.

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

`bin/focus-space-native` sintetiza esa misma combinacion, asi que mover una ventana y seguirla usa el mismo mecanismo nativo.

## Atajos de ventanas

`SUPER` es la Option izquierda.

| Atajo | Accion |
| --- | --- |
| `SUPER + H/J/K/L` | Enfocar ventana izquierda/abajo/arriba/derecha |
| `SUPER + Shift + H/J/K/L` | Intercambiar ventana con la de esa direccion |
| `Ctrl + Option + H/J/K/L` | Reinsertar/warp de ventana en esa direccion |
| `SUPER + Q` | Cerrar lo enfocado (el `killactive` de Hyprland): con varias ventanas o pestanas manda `Cmd + W`; si es la ultima ventana, `Cmd + Q`, para que la app se cierre y no quede abierta sin ventanas. Finder nunca se cierra: macOS no lo permite |
| `SUPER + Shift + Q` | Minimizar ventana enfocada |
| `SUPER + F` | Fullscreen de yabai, no fullscreen nativo de macOS |
| `SUPER + V` | Flotar la ventana y centrarla, como `float, center` de Hyprland |
| `SUPER + Space` | Alternar flotante/tile sin recolocar |
| `SUPER + Shift + E` | Balancear el arbol BSP |
| `SUPER + Shift + R` | Rotar layout |
| `SUPER + Shift + X` | Espejar layout horizontal |
| `SUPER + Shift + Y` | Espejar layout vertical |
| `Option + click izquierdo` | Mover ventana con raton |
| `Option + click derecho` | Redimensionar ventana con raton |

La Option izquierda (SUPER) y Caps Lock tambien valen como modificador de raton, porque las dos emiten `Option`.

## Modo resize

Equivalente al `submap = resize` de Hyprland. Mientras el modo esta activo, el resto de teclas no escriben.

| Atajo | Accion |
| --- | --- |
| `SUPER + R` | Entrar en el modo resize |
| `H` / `L` | Estrechar / ensanchar |
| `J` / `K` | Alargar / acortar |
| `E` | Balancear el arbol |
| `Escape` o `Return` | Salir del modo |

## Atajos de escritorios

| Atajo | Accion |
| --- | --- |
| `SUPER + 1..9` | Cambiar al escritorio 1..9, gestionado por macOS |
| `SUPER + Tab` | Ir al siguiente escritorio, con vuelta al primero |
| `SUPER + Shift + Tab` | Ir al escritorio anterior, con vuelta al ultimo |
| `SUPER + Shift + 1..9` | Mover ventana al escritorio 1..9 y seguirla |
| `Ctrl + Option + 1..9` | Mover ventana al escritorio 1..9 sin seguirla |
| `SUPER + Shift + ,` | Mover ventana al escritorio anterior y seguirla |
| `SUPER + Shift + .` | Mover ventana al escritorio siguiente y seguirla |
| `Ctrl + Option + ,` | Mover ventana al escritorio anterior sin seguirla |
| `Ctrl + Option + .` | Mover ventana al escritorio siguiente sin seguirla |

Los atajos con numeros dentro de `skhd` usan keycodes fisicos para que funcionen bien con teclado `Spanish - ISO`.

## Helper para mover ventanas

Mover una ventana pasa siempre por `bin/move-window-to-space`, nunca por `yabai -m window --space` directamente. La razon es un fallo real que tuvo esta configuracion:

**skhd vuelve a disparar el bind en cada repeticion de tecla.** Con los ajustes por defecto de macOS, la repeticion arranca a los 375 ms y luego dispara cada 90 ms. Como cada invocacion actua sobre la ventana que tiene el foco *en ese instante*, y al sacar una ventana del escritorio macOS enfoca la siguiente que quedaba, mantener el atajo pulsado un segundo **vaciaba el escritorio entero**.

El helper aplica un antirrebote de 200 ms: descarta las invocaciones que llegan demasiado seguidas y ademas refresca la marca de tiempo, de modo que mientras la tecla siga pulsada no se encadena ningun movimiento. Tambien captura el id de la ventana una sola vez, para operar sobre esa ventana concreta y no sobre "la que tenga el foco ahora".

Con `follow`, el helper delega en `bin/focus-space-native`, que sigue al escritorio sintetizando `Ctrl + Option + Cmd + N`, el hotkey nativo de Mission Control. Si macOS no responde, cae a `yabai -m space --focus`.

Si añades binds nuevos que actuen sobre la ventana enfocada y sean destructivos, ten presente este mismo patron: la repeticion de tecla los ejecutara en cadena.

## Traer la app al escritorio actual (desactivado)

`bin/bring-app-here` intentaba que al lanzar con `Cmd + Espacio` una app cuyas ventanas estan en otro escritorio, la ventana viniera al escritorio actual (como en Hyprland) en vez de saltar macOS a donde esta. **Esta desactivado porque movia ventanas solas.**

El script reaccionaba al aviso de "app en primer plano" de yabai. El problema es que macOS tambien activa apps por su cuenta, por ejemplo al llegar a un escritorio, y durante un cambio de escritorio los avisos llegan en orden y con retraso impredecibles, con yabai viendo datos desactualizados. Ademas, cada ventana que el script movia y enfocaba provocaba nuevos avisos que lo volvian a disparar. Se probaron dos parches por tiempos (ventana de gracia de 800 ms y espera de 600 ms antes de decidir) y el registro siguio mostrando esto en directo, solo cambiando de escritorio:

```
12:30:33 [bring] traigo Brave Browser de esp2 a esp3
12:30:35 [bring] traigo Brave Browser de esp3 a esp2
12:30:35 [bring] traigo Obsidian de esp1 a esp2
```

Ahora macOS se comporta como de fabrica: al activar una app, salta a su escritorio. El script sigue en `bin/` por si se retoma con otro enfoque. Para reactivarlo haria falta volver a anadir sus dos senales en `yabai/yabairc` y `defaults write com.apple.dock workspaces-auto-swoosh -bool NO && killall Dock`, sabiendo que el fallo sigue ahi.

## Ventanas fuera del mosaico

Yabai necesita acceso de accesibilidad a cada ventana para moverla y redimensionarla. A veces lo pierde (paso con Claude, recien abierto) y la ventana queda registrada pero sin ese acceso (`has-ax-reference: false`): no entra en el mosaico, conserva su tamano y tapa a las demas del escritorio.

La documentacion de yabai dice que recupera el acceso al visitar el escritorio de la ventana, pero en la 7.1.25 sobre macOS 26 no ocurre. Reiniciar yabai si lo recupera, asi que `bin/yabai-heal` lo hace solo: en cada cambio de app en primer plano, si la ventana de esa app en el escritorio visible no tiene acceso, reinicia yabai (como mucho una vez por minuto). El reinicio reconstruye el mosaico, asi que se pierden los ajustes de tamano que hubieras hecho a mano.

Algunas apps no recuperan el acceso ni reiniciando (medido: Spotify, que de todos modos flota por regla). El reinicio tiene que hacerse con la app en el escritorio visible: Bitwarden no lo recupero con un reinicio hecho desde otro escritorio, y si con el que lanzo `yabai-heal` estando delante. Quedan anotadas en `~/.local/state/yabai/apps-sin-acceso` y no provocan reinicios. Si una app nueva sigue sin acceso tras un reinicio hecho por ella, se anota sola.

Para ver que ventanas estan afectadas:

```sh
yabai -m query --windows | jq -r '.[] | select(."has-ax-reference" | not) | "\(.app) esp\(.space)"'
```

## Registro de movimientos

Todo lo que mueve ventanas o reinicia yabai deja una linea en `~/Library/Logs/yabai-wm.log` (tambien visible en Consola.app):

| Etiqueta | Origen |
| --- | --- |
| `[bring]` | `bring-app-here` trajo una app (desactivado; solo aparece en registros antiguos) |
| `[atajo]` | Un atajo de mover ventana (`SUPER + Shift + N`, `Ctrl + Option + N`) |
| `[heal]` | `yabai-heal` reinicio yabai, o anoto una app que no recupera el acceso |
| `[cerrar]` | `SUPER + Q`, con la decision tomada: `Cmd + W` o `Cmd + Q` |

Si una ventana cambia de escritorio sin que lo hayas pedido, este registro dice quien la movio. Si no aparece nada, la movio macOS o la propia app.

```sh
tail -n 30 ~/Library/Logs/yabai-wm.log
```

## Reglas de ventana

`manage=off` solo saca la ventana del tiling; **no la coloca**. Lo que aporta el equivalente a `float, center, size` de `windowrulev2` en Hyprland es el atributo `grid`, con formato `filas:columnas:inicio-x:inicio-y:ancho:alto`.

```sh
yabai -m rule --add label=spotify app="^Spotify$" manage=off grid=8:8:1:1:6:6
```

Dos detalles que marcan la diferencia:

- Los regex van anclados con `^...$` para no capturar apps de nombre parecido.
- `yabai -m rule --apply` al final de `yabairc` aplica las reglas tambien a las ventanas que ya estaban abiertas. Sin eso, solo se evaluan al crear la ventana.

Apps con nombre localizado necesitan las dos variantes, por ejemplo `^(System Settings|Ajustes del Sistema)$`.

Tambien hay reglas genericas por `subrole` para que cualquier dialogo modal flote y se centre, sin tener que enumerar apps.

## Apps, texto y media

| Atajo | Accion |
| --- | --- |
| `SUPER + Return` | Abrir una nueva ventana de Ghostty |
| `SUPER + C` | Captura de seleccion al portapapeles |
| `SUPER + Shift + C` | Captura de pantalla completa al portapapeles |
| `SUPER + P` | Play/pause multimedia |
| `SUPER + N` | Siguiente pista |
| `SUPER + B` | Pista anterior |
| `SUPER + M` | Silenciar/restaurar volumen |
| `SUPER + +` | Subir volumen |
| `SUPER + -` | Bajar volumen |

Ya no hacen falta atajos para escribir `|`, `@`, `#` o `\`: con `Option` liberada, los escribe el teclado.

## Animaciones y scripting addition

En `yabai/yabairc` estan configurados:

```sh
yabai -m config window_animation_duration 0.20
yabai -m config window_animation_easing ease_out_quint
yabai -m config window_opacity on
yabai -m config window_opacity_duration 0.20
yabai -m config active_window_opacity 1.0
yabai -m config normal_window_opacity 0.96
```

Con SIP activado, yabai **rechaza estas opciones explicitamente** y lo deja escrito en el log:

```
command 'window_animation_duration' for domain 'config' requires System Integrity Protection to be partially disabled! ignoring request..
```

Para habilitarlas hay que desactivar SIP parcialmente e instalar el scripting addition. Son **dos reinicios** y deja el sistema con menos garantias de integridad.

1. Apaga el Mac. Manten el boton de encendido hasta ver `Cargando opciones de arranque`, entra en `Opciones > Continuar > Utilidades > Terminal`.
2. En esa Terminal:
   ```
   csrutil enable --without fs --without debug --without nvram
   ```
3. Reinicia en macOS normal y ejecuta:
   ```sh
   sudo nvram boot-args=-arm64e_preview_abi
   ```
4. Reinicia otra vez y comprueba con `csrutil status`.
5. Instala la SA y la entrada de sudoers:
   ```sh
   sudo yabai --uninstall-sa; sudo yabai --install-sa
   echo "$(whoami) ALL=(root) NOPASSWD: sha256:$(shasum -a 256 $(which yabai) | cut -d " " -f 1) $(which yabai) --load-sa" | sudo tee /private/etc/sudoers.d/yabai
   ```
6. Concede a yabai el permiso de `Grabacion de pantalla`, obligatorio solo para las animaciones.
7. Reinicia yabai. `yabai/yabairc` carga la SA por si sola si detecta `/Library/ScriptingAdditions/yabai.osax`.

Mantenimiento: cada actualizacion de macOS puede romper la SA, y cada actualizacion de yabai invalida el hash de sudoers. En ambos casos el arreglo es repetir el paso 5.

El cambio entre escritorios lo anima macOS por su cuenta, sin necesidad de la SA.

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

- `Accesibilidad`: activa `yabai` y `skhd`.
- `Accesibilidad`: activa `~/.config/bin/media-control` si los controles de volumen/media no responden.
- `Automatizacion`: permite que `osascript`/`skhd` controle `System Events` si macOS lo solicita.
- `Grabacion de pantalla`: activa `yabai` si usas animaciones avanzadas.
- `Monitorizacion de entrada`: obligatoria para `karabiner-elements`; activala para `skhd` solo si macOS lo pide.
- `Inicio de sesion y extensiones`: aprueba la extension de sistema de Karabiner.

No suele hacer falta dar Acceso total al disco para esta configuracion.

## Diagnostico

```sh
yabai --version
skhd --version
csrutil status
yabai -m query --spaces
yabai -m query --windows
yabai -m rule --list
tail -n 80 /tmp/yabai_adrianql5.err.log
tail -n 80 /tmp/skhd_adrianql5.err.log
```

Para comprobar que ningun atajo pisa un simbolo:

```sh
grep -nE '^\s*(shift \+ )?alt - ' skhd/skhdrc
```

Ese comando no debe devolver nada. Si devuelve algo, ese bind esta matando un caracter.

Problemas comunes:

- Si `SUPER + Return` abre dos terminales y `SUPER + Q` cierra dos, falta `window-save-state = never` en `ghostty/config.ghostty`. Cada atajo lanza un proceso de Ghostty nuevo, y con la restauracion activa ese proceso reabria una ventana guardada ademas de la inicial.
- Si `Option + 1/2/3` no escribe `|`, `@` o `#`, es que Mission Control tiene los escritorios asignados a `Option` a secas. Reasignalos a `Ctrl + Option + Cmd`.
- Si falta `]`, busca un bind sobre `alt - 0x1E` en `skhd/skhdrc`: `]` es `Option` + la tecla `+`.
- Si `<` y `>` o `º` salen cambiados, revisa que Karabiner tenga el *keyboard type* en ISO.
- Si la Option izquierda no actua como SUPER, revisa `Monitorizacion de entrada` y la extension de sistema de Karabiner.
- Si una regla con `grid` no coloca la ventana, comprueba si esta en otro Space: sin scripting addition yabai no puede tocarla.
- Si `SUPER + 1..9` no cambia de escritorio, revisa que existan esos Spaces y que el shortcut este activado.
- Si `yabai -m query --spaces` no conecta, yabai no esta arrancado.
- Si los atajos no responden, revisa permisos de Accesibilidad para `yabai` y `skhd`.
