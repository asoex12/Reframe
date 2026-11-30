#!/usr/bin/env sh
set -eu

if [ "$#" -ne 1 ]; then
    echo "Uso: $0 /caminho/para/ppsspp" >&2
    exit 2
fi

repo=$1
script_dir=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
patch_dir="$script_dir/patches"

if [ ! -d "$repo/.git" ]; then
    echo "Erro: o caminho informado não parece ser um checkout Git do PPSSPP." >&2
    exit 2
fi

cd "$repo"
for patch in     "$patch_dir/0001-xsdk-poll-connect.patch"     "$patch_dir/0002-xsdk-poll-adhoc-readiness.patch"     "$patch_dir/0003-xsdk-poll-adhoc-server-wait.patch"
do
    git apply --check "$patch"
done

for patch in     "$patch_dir/0001-xsdk-poll-connect.patch"     "$patch_dir/0002-xsdk-poll-adhoc-readiness.patch"     "$patch_dir/0003-xsdk-poll-adhoc-server-wait.patch"
do
    git apply "$patch"
done

echo "Patches de sockets aplicados. Ainda falta compilar e testar no alvo XSDK."
