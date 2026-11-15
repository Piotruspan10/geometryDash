const vscode = require("vscode");

const LETTER_COLOR = {
  color: "#238636",
  light: { color: "#238636" },
  dark: { color: "#7ee787" }
};

function colorForNumber(value) {
  const hue = (value * 137.508) % 360;
  return {
    color: `hsl(${hue}, 82%, 68%)`,
    light: { color: `hsl(${hue}, 82%, 38%)` },
    dark: { color: `hsl(${hue}, 82%, 72%)` }
  };
}

function decorateEditor(editor, editorStates) {
  const previous = editorStates.get(editor);
  if (previous) {
    previous.forEach(decoration => decoration.dispose());
    editorStates.delete(editor);
  }

  if (editor.document.languageId !== "geometry-level") {
    return;
  }

  const numberRanges = new Map();
  const letterRanges = [];
  const tokenPattern = /\d+|[A-Za-z]+/g;
  const text = editor.document.getText();
  let match;

  while ((match = tokenPattern.exec(text)) !== null) {
    const range = new vscode.Range(
      editor.document.positionAt(match.index),
      editor.document.positionAt(match.index + match[0].length)
    );

    if (/^\d+$/.test(match[0])) {
      const value = Number(match[0]);
      if (!numberRanges.has(value)) {
        numberRanges.set(value, []);
      }
      numberRanges.get(value).push(range);
    } else {
      letterRanges.push(range);
    }
  }

  const decorations = [];
  for (const [value, ranges] of numberRanges) {
    const decoration = vscode.window.createTextEditorDecorationType(colorForNumber(value));
    decorations.push(decoration);
    editor.setDecorations(decoration, ranges);
  }

  if (letterRanges.length > 0) {
    const decoration = vscode.window.createTextEditorDecorationType(LETTER_COLOR);
    decorations.push(decoration);
    editor.setDecorations(decoration, letterRanges);
  }

  editorStates.set(editor, decorations);
}

function activate(context) {
  const editorStates = new Map();
  const updateVisibleEditors = () => {
    const visibleEditors = new Set(vscode.window.visibleTextEditors);
    for (const [editor, decorations] of editorStates) {
      if (!visibleEditors.has(editor)) {
        decorations.forEach(decoration => decoration.dispose());
        editorStates.delete(editor);
      }
    }
    vscode.window.visibleTextEditors.forEach(editor => decorateEditor(editor, editorStates));
  };

  context.subscriptions.push(
    vscode.window.onDidChangeActiveTextEditor(editor => {
      if (editor) {
        decorateEditor(editor, editorStates);
      }
    }),
    vscode.window.onDidChangeVisibleTextEditors(updateVisibleEditors),
    vscode.workspace.onDidChangeTextDocument(event => {
      vscode.window.visibleTextEditors
        .filter(editor => editor.document === event.document)
        .forEach(editor => decorateEditor(editor, editorStates));
    })
  );

  updateVisibleEditors();
}

function deactivate() {}

module.exports = { activate, deactivate };
