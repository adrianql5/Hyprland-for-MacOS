local augroup = vim.api.nvim_create_augroup("adrian", { clear = true })

local function directory_from_arg(arg)
  if not arg or arg == "" then
    return nil
  end

  local path = arg
  if path:match("^oil://") then
    path = path:gsub("^oil://", "")
  end

  path = vim.fn.fnamemodify(path, ":p")
  if vim.fn.isdirectory(path) == 1 then
    return path
  end

  return nil
end

local function cd_to_directory_arg()
  if vim.fn.argc() ~= 1 then
    return
  end

  local path = directory_from_arg(vim.fn.argv(0))
  if path then
    vim.cmd.cd(vim.fn.fnameescape(path))
  end
end

vim.api.nvim_create_autocmd("VimEnter", {
  group = augroup,
  desc = "Usar como cwd la carpeta abierta con nvim <directorio>",
  callback = cd_to_directory_arg,
})

vim.api.nvim_create_autocmd("BufEnter", {
  group = augroup,
  pattern = "oil://*",
  once = true,
  desc = "Sincronizar cwd con la carpeta inicial de Oil",
  callback = cd_to_directory_arg,
})

vim.api.nvim_create_autocmd("TextYankPost", {
  group = augroup,
  desc = "Resaltar texto copiado",
  callback = function()
    vim.highlight.on_yank({ timeout = 180 })
  end,
})

vim.api.nvim_create_autocmd("BufReadPost", {
  group = augroup,
  desc = "Volver a la ultima posicion del archivo",
  callback = function(event)
    local mark = vim.api.nvim_buf_get_mark(event.buf, '"')
    local lines = vim.api.nvim_buf_line_count(event.buf)

    if mark[1] > 0 and mark[1] <= lines then
      pcall(vim.api.nvim_win_set_cursor, 0, mark)
    end
  end,
})

vim.api.nvim_create_autocmd("LspAttach", {
  group = augroup,
  desc = "Atajos LSP por buffer",
  callback = function(event)
    local opts = function(desc)
      return { buffer = event.buf, desc = desc }
    end

    vim.keymap.set("n", "gd", vim.lsp.buf.definition, opts("Ir a definicion"))
    vim.keymap.set("n", "gD", vim.lsp.buf.declaration, opts("Ir a declaracion"))
    vim.keymap.set("n", "gi", vim.lsp.buf.implementation, opts("Ir a implementacion"))
    vim.keymap.set("n", "gr", vim.lsp.buf.references, opts("Buscar referencias"))
    vim.keymap.set("n", "K", vim.lsp.buf.hover, opts("Documentacion"))
    vim.keymap.set("n", "<leader>rn", vim.lsp.buf.rename, opts("Renombrar simbolo"))
    vim.keymap.set({ "n", "x" }, "<leader>ca", vim.lsp.buf.code_action, opts("Accion de codigo"))
    vim.keymap.set("n", "<leader>cd", vim.diagnostic.open_float, opts("Diagnostico en linea"))
    vim.keymap.set("n", "]d", function()
      vim.diagnostic.jump({ count = 1, float = true })
    end, opts("Diagnostico siguiente"))
    vim.keymap.set("n", "[d", function()
      vim.diagnostic.jump({ count = -1, float = true })
    end, opts("Diagnostico anterior"))

    local client = vim.lsp.get_client_by_id(event.data.client_id)
    if
      client
      and client:supports_method(vim.lsp.protocol.Methods.textDocument_documentHighlight, event.buf)
    then
      local highlight_group =
        vim.api.nvim_create_augroup("adrian-lsp-highlight-" .. event.buf, { clear = true })

      vim.api.nvim_create_autocmd({ "CursorHold", "CursorHoldI" }, {
        group = highlight_group,
        buffer = event.buf,
        callback = vim.lsp.buf.document_highlight,
      })

      vim.api.nvim_create_autocmd({ "CursorMoved", "CursorMovedI" }, {
        group = highlight_group,
        buffer = event.buf,
        callback = vim.lsp.buf.clear_references,
      })
    end
  end,
})
