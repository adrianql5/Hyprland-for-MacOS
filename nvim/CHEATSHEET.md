# Neovim cheatsheet

La tecla lider es `Space`.

## Basico

| Atajo | Accion |
| --- | --- |
| `<leader>w` | Guardar archivo |
| `<leader>q` | Cerrar ventana |
| `<leader>Q` | Salir de Neovim |
| `<Esc>` | Limpiar resaltado de busqueda |
| `<leader>ut` | Alternar transparencia del tema |
| `jk` / `kj` en insert | Salir a normal mode |

## Archivos y busqueda

Abrir una carpeta:

```sh
nvim .
nvim ~/ruta/proyecto
```

| Atajo | Accion |
| --- | --- |
| `<leader>e` | Abrir Oil |
| `<leader>E` | Abrir Oil desde el cwd |
| `-` | Abrir directorio actual con Oil |
| `<CR>` en Oil | Abrir archivo o entrar en carpeta |
| `-` en Oil | Subir a la carpeta padre |
| `_` en Oil | Volver al cwd |
| `g.` en Oil | Mostrar/ocultar archivos ocultos |
| `q` en Oil | Cerrar Oil |
| `<leader>ff` | Buscar archivos |
| `<leader>fg` | Buscar texto |
| `<leader>fb` | Buscar buffers |
| `<leader>fh` | Buscar ayuda |
| `<leader>fr` | Archivos recientes |
| `<leader>ft` | Buscar TODOs |

## Buffers y ventanas

| Atajo | Accion |
| --- | --- |
| `<C-h>` | Ir a ventana izquierda |
| `<C-j>` | Ir a ventana inferior |
| `<C-k>` | Ir a ventana superior |
| `<C-l>` | Ir a ventana derecha |
| `<leader>bd` | Cerrar buffer |
| `<leader>bn` / `]b` | Buffer siguiente |
| `<leader>bp` / `[b` | Buffer anterior |

## Codigo y LSP

| Atajo | Accion |
| --- | --- |
| `gd` | Ir a definicion |
| `gD` | Ir a declaracion |
| `gi` | Ir a implementacion |
| `gr` | Buscar referencias |
| `K` | Documentacion hover |
| `<leader>rn` | Renombrar simbolo |
| `<leader>ca` | Accion de codigo |
| `<leader>cf` | Formatear archivo |
| `<leader>cd` | Ver diagnostico en linea |
| `]d` / `[d` | Diagnostico siguiente/anterior |
| `<leader>xx` | Diagnosticos del workspace |
| `<leader>xX` | Diagnosticos del buffer |
| `<leader>cs` | Simbolos del archivo |
| `<leader>cl` | Vista LSP en Trouble |

## Autocompletado

| Atajo | Accion |
| --- | --- |
| `<C-Space>` | Abrir completado |
| `<Tab>` | Siguiente sugerencia o saltar snippet |
| `<S-Tab>` | Sugerencia anterior o salto anterior |
| `<CR>` | Confirmar sugerencia |
| `<C-e>` | Cerrar completado |

## Git hunks

| Atajo | Accion |
| --- | --- |
| `]h` / `[h` | Hunk siguiente/anterior |
| `<leader>hs` | Stage hunk |
| `<leader>hr` | Reset hunk |
| `<leader>hS` | Stage buffer |
| `<leader>hu` | Deshacer stage hunk |
| `<leader>hp` | Previsualizar hunk |
| `<leader>hb` | Blame de la linea |

## Plugins

| Atajo/comando | Accion |
| --- | --- |
| `<leader>pl` | Abrir Lazy |
| `<leader>pm` | Abrir Mason |
| `:Lazy sync` | Instalar/sincronizar plugins |
| `:Lazy update` | Actualizar plugins |
| `:Mason` | Gestionar LSPs, formatters y herramientas |
| `:TSUpdate` | Actualizar parsers de Treesitter |
