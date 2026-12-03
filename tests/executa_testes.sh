#!/bin/bash

set -e

PROGRAMA="$1"
ENTRADA="$2"
ESPERADO="$3"
STATUS_ESPERADO="$4"

SAIDA=$(mktemp)
trap 'rm -f "$SAIDA"' EXIT

if "$PROGRAMA" < "$ENTRADA" > "$SAIDA"; then
    STATUS=0
else
    STATUS=$?
fi

if [ "$STATUS" -ne "$STATUS_ESPERADO" ]; then
    exit 1
fi

if diff -u "$ESPERADO" "$SAIDA"; then
    echo "Teste passou =)"
else
    echo "Teste falhou :("
    exit 1
fi