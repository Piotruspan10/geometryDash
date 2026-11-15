const vscode = require("vscode");

const LETTER_ONLY_COLOR = {
  color: "#b07de8",
  light: { color: "#7b2cbf" },
  dark: { color: "#cda4f5" }
};

const CELL_PATTERN = /[A-Za-z0-9]+/g;
const NUMBER_CELL_PATTERN = /^\d+[A-Za-z]*$/;
const LETTER_CELL_PATTERN = /^[A-Za-z]+$/;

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

  const numberRanges = new Map();
  const letterOnlyRanges = [];
  const text = editor.document.getText();
  let lineStart = 0;

  while (lineStart <= text.length) {
    const lineFeedIndex = text.indexOf("\n", lineStart);
    const carriageReturnIndex = text.indexOf("\r", lineStart);
    let newlineIndex = lineFeedIndex;
    if (carriageReturnIndex !== -1 && (newlineIndex === -1 || carriageReturnIndex < newlineIndex)) {
      newlineIndex = carriageReturnIndex;
    }
    const lineEnd = newlineIndex === -1 ? text.length : newlineIndex;
    const line = text.slice(lineStart, lineEnd);
    const cells = [];
    let cellMatch;
    let previousEnd = -1;

    CELL_PATTERN.lastIndex = 0;
    while ((cellMatch = CELL_PATTERN.exec(line)) !== null) {
      const cell = cellMatch[0];
      const validCell = NUMBER_CELL_PATTERN.test(cell) || LETTER_CELL_PATTERN.test(cell);
      const separator = previousEnd === -1 ? "" : line.slice(previousEnd, cellMatch.index);
      const commaSeparated = /^[ \t]*,[ \t]*$/.test(separator);

      if (!validCell || (cells.length > 0 && !commaSeparated)) {
        addCellRanges(cells, lineStart, editor, numberRanges, letterOnlyRanges);
        cells.length = 0;
      }

      if (validCell) {
        cells.push(cellMatch);
      }
      previousEnd = cellMatch.index + cell.length;
    }

    addCellRanges(cells, lineStart, editor, numberRanges, letterOnlyRanges);
    if (newlineIndex === -1) {
      break;
    }
    lineStart = newlineIndex + (text[newlineIndex] === "\r" && text[newlineIndex + 1] === "\n" ? 2 : 1);
  }

  const decorations = [];
  for (const [value, ranges] of numberRanges) {
    const decoration = vscode.window.createTextEditorDecorationType(colorForNumber(value));
    decorations.push(decoration);
    editor.setDecorations(decoration, ranges);
  }

  if (letterOnlyRanges.length > 0) {
    const decoration = vscode.window.createTextEditorDecorationType(LETTER_ONLY_COLOR);
    decorations.push(decoration);
    editor.setDecorations(decoration, letterOnlyRanges);
  }

  if (decorations.length > 0) {
    editorStates.set(editor, decorations);
  }
}

function addCellRanges(cells, lineStart, editor, numberRanges, letterOnlyRanges) {
  if (cells.length < 8) {
    return;
  }

  for (const cell of cells) {
    const range = new vscode.Range(
      editor.document.positionAt(lineStart + cell.index),
      editor.document.positionAt(lineStart + cell.index + cell[0].length)
    );
    const numberMatch = /^(\d+)/.exec(cell[0]);

    if (numberMatch) {
      const value = Number(numberMatch[1]);
      if (!numberRanges.has(value)) {
        numberRanges.set(value, []);
      }
      numberRanges.get(value).push(range);
    } else {
      letterOnlyRanges.push(range);
    }
  }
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
