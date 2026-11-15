# Geometry Level Colors

This VS Code extension detects comma-separated rows with at least eight cells
in any open text file, regardless of its extension. This includes rows stored
as strings inside JSON files. It does not modify the file.

Each distinct number gets its own color. Letters attached to a number share
that number's color (so `2M` is all one color). Letter-only cells use a
separate fallback color.

## Try it in VS Code

1. Open this `geometry-level-colors` folder in VS Code.
2. Press **F5** to launch an Extension Development Host.
3. In the new window, open any text file containing comma-separated level rows.

## Install it

To install it into your regular VS Code window, open PowerShell in this folder
and package it as a VSIX. `npm.cmd` and `vsce.cmd` avoid PowerShell's script
execution-policy block:

```powershell
npm.cmd install --global @vscode/vsce
vsce.cmd package
```

This creates `geometry-level-colors-0.2.0.vsix`. In VS Code, run
**Extensions: Install from VSIX...** and select that file. Reload VS Code if
prompted.
