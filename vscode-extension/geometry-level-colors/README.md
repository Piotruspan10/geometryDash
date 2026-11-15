# Geometry Level Colors

This VS Code extension colors each numeric value differently and colors every
letter the same way. For example, `10B` shows `10` in its number color and `B`
in the shared letter color. It does not modify the level file.

The extension only activates for `.txt` files inside `assets/levels/`.

## Try it in VS Code

1. Open this `geometry-level-colors` folder in VS Code.
2. Press **F5** to launch an Extension Development Host.
3. In the new window, open a level file from the project's `assets/levels/`
   folder.

## Install it

To install it into your regular VS Code window, package this folder as a VSIX
using `@vscode/vsce`:

```powershell
npx --yes @vscode/vsce package
```

Then run **Extensions: Install from VSIX...** in VS Code and select the
generated `.vsix` file.
