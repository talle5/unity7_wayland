#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
MODE="format"

if [[ "${1:-}" == "--check" ]]; then
    MODE="check"
elif [[ $# -gt 0 ]]; then
    echo "Uso: $0 [--check]" >&2
    exit 1
fi

if ! command -v clang-format >/dev/null 2>&1; then
    echo "Erro: clang-format não encontrado no PATH." >&2
    exit 1
fi

mapfile -d '' FILES < <(
    find "$ROOT_DIR" \
        \( -path "$ROOT_DIR/.git" -o -path "$ROOT_DIR/build" -o -path "$ROOT_DIR/resources" \) -prune \
        -o -type f \
        \( -name '*.h' -o -name '*.hpp' -o -name '*.hh' -o -name '*.c' -o -name '*.cpp' -o -name '*.cc' -o -name '*.cxx' \) \
        ! -name 'stb_image.h' \
        ! -name 'stb_truetype.h' \
        ! -name 'StbImpl.cpp' \
        -print0 | sort -z
)

if [[ ${#FILES[@]} -eq 0 ]]; then
    echo "Nenhum arquivo C/C++ encontrado."
    exit 0
fi

if [[ "$MODE" == "check" ]]; then
    echo "Verificando formatação de ${#FILES[@]} arquivos..."
    clang-format -style=file --dry-run --Werror "${FILES[@]}"
    echo "OK: todos os ${#FILES[@]} arquivos estão formatados."
else
    echo "Formatando ${#FILES[@]} arquivos com clang-format..."
    clang-format -style=file -i "${FILES[@]}"
    echo "Concluído: ${#FILES[@]} arquivos formatados."
fi
