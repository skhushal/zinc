#!/bin/sh
set -eu

cat > ".clang-format" <<'EOF'
Language: C
Standard: Latest

IndentWidth: 2
TabWidth: 2
UseTab: Never
ColumnLimit: 100
BreakBeforeBraces: Attach
PointerAlignment: Left
AlignOperands: AlignAfterOperator
MaxEmptyLinesToKeep: 1

AllowShortLoopsOnASingleLine: true
AllowShortIfStatementsOnASingleLine: AllIfsAndElse
AllowShortBlocksOnASingleLine: Always
AlignEscapedNewlines: Right

AlignAfterOpenBracket: Align
AllowShortFunctionsOnASingleLine: None
SpaceBeforeParens: Never
SpacesInParentheses: false
SpacesInSquareBrackets: false
SpacesInAngles: Never

ReflowComments: IndentOnly
AlignTrailingComments:
  Kind: Always
  OverEmptyLines: 2
  AlignPPAndNotPP: true

IncludeBlocks: Merge
SortIncludes:
  Enabled: true
  IgnoreCase: true

EOF

find . \
  -type f \( -name "*.h" -o -name "*.c" \) \
  -exec clang-format \
  -i {} +

rm ".clang-format"
