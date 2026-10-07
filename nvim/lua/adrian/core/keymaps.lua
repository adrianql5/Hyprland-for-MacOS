local map = vim.keymap.set

map({ "n", "v" }, "<Space>", "<Nop>", { silent = true })

map("n", "<leader>w", "<cmd>write<cr>", { desc = "Guardar archivo" })
map("n", "<leader>q", "<cmd>quit<cr>", { desc = "Cerrar ventana" })
map("n", "<leader>Q", "<cmd>qa<cr>", { desc = "Salir de Neovim" })
map("n", "<Esc>", "<cmd>nohlsearch<cr>", { desc = "Limpiar busqueda" })

map("i", "jk", "<Esc>", { desc = "Salir de insert" })
map("i", "kj", "<Esc>", { desc = "Salir de insert" })

map("n", "<C-h>", "<C-w>h", { desc = "Ventana izquierda" })
map("n", "<C-j>", "<C-w>j", { desc = "Ventana abajo" })
map("n", "<C-k>", "<C-w>k", { desc = "Ventana arriba" })
map("n", "<C-l>", "<C-w>l", { desc = "Ventana derecha" })

map("n", "<leader>bd", "<cmd>bdelete<cr>", { desc = "Cerrar buffer" })
map("n", "<leader>bn", "<cmd>bnext<cr>", { desc = "Buffer siguiente" })
map("n", "<leader>bp", "<cmd>bprevious<cr>", { desc = "Buffer anterior" })
map("n", "]b", "<cmd>bnext<cr>", { desc = "Buffer siguiente" })
map("n", "[b", "<cmd>bprevious<cr>", { desc = "Buffer anterior" })

map("n", "<leader>pl", "<cmd>Lazy<cr>", { desc = "Abrir Lazy" })
map("n", "<leader>ut", function()
  require("adrian.theme").toggle_transparency()
end, { desc = "Alternar transparencia" })

map("v", "<", "<gv", { desc = "Indentar izquierda" })
map("v", ">", ">gv", { desc = "Indentar derecha" })
map("v", "J", ":m '>+1<cr>gv=gv", { desc = "Mover seleccion abajo" })
map("v", "K", ":m '<-2<cr>gv=gv", { desc = "Mover seleccion arriba" })
