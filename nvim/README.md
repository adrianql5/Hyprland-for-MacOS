# Neovim

Configuracion modular de Neovim pensada para usarla a diario y subirla a GitHub.
El tema es oscuro pero no negro puro: `catppuccin-macchiato`, con colores suaves,
contraste comodo y transparencia desactivada por defecto.

## Requisitos

| Herramienta | Uso |
| --- | --- |
| `nvim >= 0.11` | Base de la configuracion. Probada con `0.12.3` |
| `git` | Clonar `lazy.nvim` y los plugins |
| `ripgrep` | Busqueda de texto con Telescope |
| `fd` | Busqueda rapida de archivos con Telescope |
| `make` | Compilar `telescope-fzf-native`, si esta disponible |
| `node`/`npm` | Algunos LSP instalados por Mason, como TypeScript/Pyright |
| Nerd Font | Opcional, mejora los iconos de archivos |

## Instalacion

Si este repo vive como `~/.config`, no hace falta crear enlaces: Neovim leera
directamente `~/.config/nvim/init.lua`.

Primera sincronizacion:

```sh
nvim --headless "+Lazy! sync" +qa
```

Luego abre Neovim normalmente:

```sh
nvim
```

Para abrir un proyecto/carpeta y navegar desde ahi:

```sh
nvim .
nvim ~/ruta/proyecto
```

Oil se abre como explorador de archivos. Con `<CR>` entras/abres, con `-`
subes a la carpeta padre y con `<leader>E` vuelves a abrir el explorador desde
el directorio de trabajo actual.

En insert mode, puedes pulsar `jk` o `kj` para ejecutar `Escape` y volver a
normal mode sin mover la mano hasta la tecla Escape.

Comandos utiles:

```vim
:Lazy
:Mason
:checkhealth
:TSUpdate
```

## Estructura

| Ruta | Uso |
| --- | --- |
| `init.lua` | Punto de entrada |
| `lua/adrian/core/options.lua` | Opciones de Neovim |
| `lua/adrian/core/keymaps.lua` | Atajos globales |
| `lua/adrian/core/autocmds.lua` | Autocomandos y atajos LSP por buffer |
| `lua/adrian/lazy.lua` | Bootstrap y setup de `lazy.nvim` |
| `lua/adrian/theme.lua` | Opciones del tema y toggle de transparencia |
| `lua/adrian/plugins/editor.lua` | Busqueda, archivos, Git, Treesitter |
| `lua/adrian/plugins/ui.lua` | Lualine, Which Key, Trouble, indentacion |
| `lua/adrian/plugins/coding.lua` | LSP, Mason, completado y formato |
| `CHEATSHEET.md` | Resumen rapido de atajos |

## Plugins principales

| Plugin | Uso |
| --- | --- |
| `lazy.nvim` | Gestor de plugins |
| `catppuccin` | Tema oscuro `macchiato` |
| `oil.nvim` | Explorador de archivos editable |
| `telescope.nvim` | Busqueda de archivos, texto, buffers y ayuda |
| `nvim-treesitter` | Resaltado y parsing moderno |
| `gitsigns.nvim` | Hunk signs, stage/reset/blame |
| `which-key.nvim` | Ayuda visual de atajos |
| `lualine.nvim` | Barra de estado |
| `mason.nvim` + `mason-lspconfig.nvim` | Instalacion y activacion de LSPs |
| `nvim-cmp` + `LuaSnip` | Autocompletado |
| `conform.nvim` | Formateo manual con fallback a LSP |
| `trouble.nvim` | Vista de diagnosticos, simbolos y referencias |
| `todo-comments.nvim` | Busqueda de `TODO`, `FIX`, `NOTE`, etc. |

`nvim-treesitter` esta fijado a la rama `master` para mantener la API clasica
con `ensure_installed` y evitar depender del `tree-sitter` CLI global.

## GitHub

- Puedes versionar toda la carpeta `nvim/`.
- Si se genera `lazy-lock.json`, conviene subirlo para fijar versiones de plugins.
- No hay secretos en esta configuracion.
- El estado local de Neovim vive fuera del repo, normalmente en `~/.local/share/nvim`,
  `~/.local/state/nvim` y `~/.cache/nvim`.
- La carpeta `spell/` puede contener diccionarios personales; revisala antes de subirla
  si anades palabras propias.

## Tema

El tema principal se llama:

```vim
:colorscheme catppuccin
```

La transparencia esta desactivada por defecto para evitar que Neovim herede el
fondo negro del terminal. Puedes alternarla con:

```vim
<leader>ut
```
