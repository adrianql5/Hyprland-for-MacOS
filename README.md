# macOS tiling con yabai + skhd

Tras mucho tiempo usando Debian con Hyprland, acabé comprando un MacBook por mi descontento con el hardware y la calidad de mi antiguo portátil. También influyó la integración del MacBook con el iPad y el iPhone. Aun así, venía muy acostumbrado al flujo de Hyprland y echaba en falta algo parecido en macOS, así que intenté recrearlo con las herramientas disponibles, aunque con limitaciones inevitables. Lo que sigo echando de menos de Linux es la libertad para ampliar componentes y decidir hasta dónde modificar el sistema, algo que en el ecosistema de Apple está mucho más cerrado.

## Limitaciones frente a Hyprland

Esta configuracion no convierte macOS en un entorno tipo Hyprland ni reemplaza su window manager. Usa `yabai` y `skhd` para acercar algunos flujos de tiling y atajos, pero sigue limitada por las APIs, permisos y decisiones internas de macOS.

- No hay control real del compositor: macOS sigue gestionando Mission Control, Spaces, animaciones del sistema, pantalla completa nativa y muchas decisiones de foco.
- Los escritorios no son workspaces de Hyprland. Son Spaces de macOS, con sus reglas, transiciones y limitaciones.
- Algunas funciones avanzadas de `yabai`, como animaciones de frame y ciertos controles de ventana, requieren scripting-addition y SIP parcialmente desactivado.
- Algunas apps de macOS pueden ignorar o limitar acciones como cerrar, enfocar, mover, redimensionar o tilear ventanas.
- No hay equivalencia directa con reglas de Hyprland para monitores, layer-shell, decoraciones, blur, input, gestures, portals o binds complejos.
- `skhd` captura atajos globales, pero no tiene el mismo contexto ni la misma integracion que los binds nativos de Hyprland.
- Los atajos de escritorios mezclan mecanismos de macOS, `yabai` y helpers propios; pueden depender de permisos de Accesibilidad y Automatizacion.
- El comportamiento puede cambiar entre versiones de macOS, `yabai` y `skhd`.

Configuracion de macOS inspirada en Hyprland: `yabai` gestiona el layout BSP y `skhd` captura atajos globales. La idea principal es usar `Option` como tecla mod, dejando `Command` libre para las apps.

## Archivos

| Ruta | Uso |
| --- | --- |
| `yabai/yabairc` | Layout, gaps, reglas, opacidad y animaciones de yabai |
| `skhd/skhdrc` | Atajos de teclado |
| `bin/focus-space-native` | Helper para mover una ventana a otro escritorio y seguirla |
| `bin/kill-focused-window-app` | Helper para matar el proceso de la app de la ventana enfocada |
| `bin/media-control.c` | Fuente del helper de controles multimedia y volumen |
| `AutoRaise/config` | Config opcional de AutoRaise |
| `gh/config.yml` | Config basica de GitHub CLI sin credenciales |

## Requisitos

- macOS con varios Spaces creados en Mission Control.
- `yabai` y `skhd` instalados.
- Xcode Command Line Tools para compilar `bin/media-control`.
- `jq` opcional para que `bin/kill-focused-window-app` lea el PID desde yabai antes de caer a `System Events`.
- Permisos de Accesibilidad para `yabai` y `skhd`.
- Permiso de Automatizacion/Accesibilidad para `osascript`/`System Events` si macOS lo pide.
- Permiso de Grabacion de pantalla para `yabai` si quieres usar animaciones de frame.
- Scripting-addition de yabai y SIP parcialmente desactivado si quieres que `window_animation_duration` funcione.

Sin scripting-addition/SIP parcial, el tiling y los atajos funcionan, pero algunas animaciones avanzadas de yabai quedan ignoradas por macOS.

## Subir a GitHub

El repositorio ignora `gh/hosts.yml` porque GitHub CLI puede guardar ahi `oauth_token`. Tambien ignora `bin/media-control`, que es un binario generado localmente desde `bin/media-control.c`.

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

## Configurar cambio de escritorio

El cambio directo de escritorio con `Option + 1..9` se gestiona desde macOS, no desde `skhd`. Esto es mas limpio y conserva la transicion nativa de Spaces.

1. Crea los escritorios que quieras usar en Mission Control.
2. Ve a `Ajustes del Sistema > Escritorio y Dock > Mission Control`.
3. Desactiva `Reorganizar Spaces automaticamente segun el uso mas reciente`.
4. Ve a `Ajustes del Sistema > Teclado > Funciones rapidas de teclado > Mission Control`.
5. Activa `Cambiar al escritorio 1`, `Cambiar al escritorio 2`, etc.
6. Asigna `Option + 1`, `Option + 2`, etc. a cada escritorio.

Si no aparecen los escritorios 2, 3, 4, etc., crea primero esos Spaces en Mission Control y vuelve a abrir Ajustes. No anadas `Option + 1..9` a `skhd/skhdrc`; deben quedar libres para macOS.

## Atajos de ventanas

| Atajo | Accion |
| --- | --- |
| `Option + H/J/K/L` | Enfocar ventana izquierda/abajo/arriba/derecha |
| `Shift + Option + H/J/K/L` | Intercambiar ventana con la de esa direccion |
| `Ctrl + Option + H/J/K/L` | Reinsertar/warp de ventana en esa direccion |
| `Option + Q` | Matar el proceso de la app de la ventana enfocada |
| `Shift + Option + Q` | Minimizar ventana enfocada |
| `Option + F` | Fullscreen de yabai, no fullscreen nativo de macOS |
| `Shift + Option + F` | Alias de fullscreen de yabai |
| `Option + Space` | Alternar flotante/tile |
| `Shift + Option + E` | Balancear el arbol BSP |
| `Shift + Option + R` | Rotar layout |
| `Shift + Option + X` | Espejar layout horizontal |
| `Shift + Option + Y` | Espejar layout vertical |
| `Option + -` | Reducir ancho de la ventana |
| `Option + +` | Aumentar ancho de la ventana |
| `Option + click izquierdo` | Mover ventana con raton |
| `Option + click derecho` | Redimensionar ventana con raton |

## Atajos de escritorios

| Atajo | Accion |
| --- | --- |
| `Option + 1..9` | Cambiar al escritorio 1..9, configurado desde Ajustes de macOS |
| `Option + Tab` | Ir al siguiente escritorio, con vuelta al primero |
| `Shift + Option + Tab` | Ir al escritorio anterior, con vuelta al ultimo |
| `Shift + Option + 1..9` | Mover ventana al escritorio 1..9 y seguirla |
| `Ctrl + Option + 1..9` | Mover ventana al escritorio 1..9 sin seguirla |
| `Shift + Option + ,` | Mover ventana al escritorio anterior y seguirla |
| `Shift + Option + .` | Mover ventana al escritorio siguiente y seguirla |
| `Ctrl + Option + ,` | Mover ventana al escritorio anterior sin seguirla |
| `Ctrl + Option + .` | Mover ventana al escritorio siguiente sin seguirla |

Los atajos con numeros dentro de `skhd` usan keycodes fisicos para que funcionen bien con teclado `Spanish - ISO`.

## Helper para mover y seguir

`Shift + Option + 1..9` usa `bin/focus-space-native`: mueve la ventana con yabai y luego intenta seguir el escritorio con el mecanismo nativo. Si macOS no responde, cae a `yabai -m space --focus`.

Para que el helper pueda usar la transicion nativa sin ocupar `Option + 1..9`, esta configuracion espera los hotkeys ocultos `Ctrl + Cmd + Option + 1..9`. Puedes crearlos con:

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
killall SystemUIServer
killall Dock
```

Esto no sustituye la configuracion manual de `Option + 1..9` en Ajustes; solo ayuda al atajo de mover ventana y seguirla.

## Apps, texto y media

| Atajo | Accion |
| --- | --- |
| `Option + Return` | Abrir una nueva ventana de Ghostty |
| `Ctrl + 1` | Escribir `|` |
| `Ctrl + 2` | Escribir `@` |
| `Ctrl + 3` | Escribir `#` |
| `Ctrl + º` | Escribir `\` |
| `Ctrl + Option + C` | Captura de seleccion en el escritorio |
| `Shift + Ctrl + Option + C` | Captura de pantalla completa en el escritorio |
| `Ctrl + Option + P` | Play/pause multimedia |
| `Ctrl + Option + N` | Siguiente pista |
| `Ctrl + Option + B` | Pista anterior |
| `Ctrl + Option + M` | Silenciar/restaurar volumen |
| `Ctrl + Option + +` | Subir volumen |
| `Ctrl + Option + -` | Bajar volumen |

## Animaciones

En `yabai/yabairc` estan configurados:

```sh
yabai -m config window_animation_duration 0.30
yabai -m config window_animation_easing ease_in_out_cubic
yabai -m config window_opacity on
yabai -m config window_opacity_duration 0.20
yabai -m config active_window_opacity 1.0
yabai -m config normal_window_opacity 0.96
```

La opacidad se aplica si yabai tiene los permisos necesarios. La animacion de frame (`window_animation_duration`) requiere scripting-addition y SIP parcialmente desactivado; sin eso yabai la ignora y deja el valor activo en `0.0`.

El cambio entre escritorios lo anima macOS cuando `Option + 1..9` se configura desde Mission Control.

## Permisos

En `Ajustes del Sistema > Privacidad y seguridad`:

- `Accesibilidad`: activa `yabai` y `skhd`.
- `Accesibilidad`: activa `~/.config/bin/media-control` si los controles de volumen/media no responden.
- `Automatizacion`: permite que `osascript`/`skhd` controle `System Events` si macOS lo solicita.
- `Grabacion de pantalla`: activa `yabai` si usas animaciones avanzadas.
- `Monitorizacion de entrada`: activala para `skhd` solo si macOS lo pide.

No suele hacer falta dar Acceso total al disco para esta configuracion.

## Diagnostico

```sh
yabai --version
skhd --version
yabai -m query --spaces
yabai -m query --windows
tail -n 80 /tmp/yabai_adrianql5.err.log
tail -n 80 /tmp/skhd_adrianql5.err.log
```

Problemas comunes:

- Si `Option + 1..9` escribe simbolos, el atajo no esta capturado por macOS. Configuralo en Mission Control.
- Si `Option + 1..9` no cambia de escritorio, revisa que existan esos Spaces y que el shortcut este activado.
- Si `Shift + Option + 1..9` mueve pero no sigue con animacion, revisa los hotkeys ocultos del helper o acepta el fallback de yabai.
- Si `yabai -m query --spaces` no conecta, yabai no esta arrancado.
- Si los atajos no responden, revisa permisos de Accesibilidad para `yabai` y `skhd`.
