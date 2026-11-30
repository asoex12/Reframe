# Auditoria do CMake — Majong PPSSPP 360 v0.0.1-dev2

Data da auditoria: 29/11/2026.

## O que existe no pacote

Há dois projetos CMake diferentes, com finalidades separadas:

- `CMakeLists.txt` na raiz: harness de testes do computador. Por padrão compila o diagnóstico POSIX e a máquina de estados; não gera `.xex`.
- `xsdk/netprobe/CMakeLists.txt`: alvo de título Xbox 360, que só pode ser configurado com o toolchain oficial do xSDK.

Essa separação é intencional. O erro anterior no CMake do alvo Xbox poderia ser pouco claro se a pessoa tentasse configurá-lo sem o toolchain. A revisão adicionou verificações explícitas para impedir que um build host seja confundido com um build PowerPC.

## Comparação com o xSDK oficial

O `cmake/xsdk.cmake` oficial define `XSDK`, `XSDK_ROOT`, `CMAKE_SYSTEM_PROCESSOR=powerpc`, seleciona `powerpc-xsdk-elf-gcc` e declara `xsdk_add_xex()`. A função `xsdk_add_xex(target ...)` adiciona a etapa de pós-build que empacota o ELF como `.xex`.

O `samples/template/CMakeLists.txt` oficial usa CMake 3.25, `project(... C)`, `add_executable`, C17, extensões C habilitadas, avisos `-Wall -Wextra -Werror` e `xsdk_add_xex(target)`. O alvo deste pacote segue esse formato.

Referências oficiais consultadas:

- https://github.com/xenosworks/xsdk/blob/main/cmake/xsdk.cmake
- https://github.com/xenosworks/xsdk/blob/main/samples/template/CMakeLists.txt
- https://github.com/xenosworks/xsdk/blob/main/docs/GETTING_STARTED.md

## Verificações adicionadas

O alvo `xsdk/netprobe` agora interrompe a configuração com mensagem clara se:

1. o projeto não estiver sendo configurado pelo toolchain do xSDK (`XSDK` ausente);
2. a arquitetura reportada não for `powerpc`;
3. o compilador não terminar em `powerpc-xsdk-elf-gcc`;
4. `XSDK_ROOT/build/libxsdk.a` não existir;
5. a função `xsdk_add_xex()` não estiver disponível.

Também define C17/GNU C explicitamente, inclui os headers do xSDK e informa nome/versão ao empacotador XEX. O script `scripts/build_xsdk.sh` checa os caminhos necessários antes de chamar CMake/Ninja.

## Validação feita nesta sessão

- CMake raiz sem opções especiais: configurou e compilou; CTest passou 2/2.
- Diagnóstico host: UDP localhost, descritor 64 monitorado por `poll()` e TCP localhost passaram.
- Script de build xSDK: sintaxe shell validada.
- Alvo xSDK sem toolchain: foi corretamente recusado com mensagem indicando o caminho do toolchain.
- Integração CMake simulada: foi usado um toolchain/SDK fictício e um wrapper com nome de compilador PowerPC que encaminhava para GCC host. O código C compilou, o hook simulado de `xsdk_add_xex()` executou e criou um arquivo placeholder de zero bytes. Isso testa a estrutura e o fluxo do CMake, **não** compila para PowerPC nem produz um XEX válido.

## O que continua sem validação

O toolchain real do xSDK e o seu `libxsdk.a` não estão instalados neste ambiente. Portanto, não houve compilação com `powerpc-xsdk-elf-gcc`, link contra `libxsdk.a`, execução de `elf2xex.py`, nem boot no console. A criação do `.xex` real continua pendente.
