local M = {}

function M.catppuccin_opts()
  return {
    flavour = "macchiato",
    transparent_background = vim.g.adrian_transparent == true,
    term_colors = true,
    show_end_of_buffer = false,
    custom_highlights = function(colors)
      if not vim.g.adrian_transparent then
        return {}
      end
      -- Con Ghostty translucido, surface1 (el gris por defecto) se pierde sobre cuadros claros.
      return { LineNr = { fg = colors.overlay1 } }
    end,
    styles = {
      comments = { "italic" },
      conditionals = { "italic" },
      keywords = { "bold" },
      types = { "italic" },
    },
    integrations = {
      cmp = true,
      gitsigns = true,
      indent_blankline = {
        enabled = true,
        scope_color = "mauve",
      },
      mason = true,
      native_lsp = {
        enabled = true,
        underlines = {
          errors = { "undercurl" },
          hints = { "undercurl" },
          information = { "undercurl" },
          warnings = { "undercurl" },
        },
      },
      telescope = {
        enabled = true,
      },
      treesitter = true,
      trouble = true,
      which_key = true,
    },
  }
end

function M.apply()
  require("catppuccin").setup(M.catppuccin_opts())
  vim.cmd.colorscheme("catppuccin")
end

function M.toggle_transparency()
  local transparent = vim.g.adrian_transparent == true
  vim.g.adrian_transparent = not transparent
  M.apply()
  vim.notify("Transparencia: " .. (vim.g.adrian_transparent and "on" or "off"))
end

return M
