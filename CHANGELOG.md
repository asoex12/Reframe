# Changelog

## v0.0.1-dev2 — 29/11/2026

- Acrescentado diagnóstico C para sockets UDP/TCP POSIX/xsdk.
- Preservada e reintroduzida a máquina de estados Ad Hoc, agora com 20 verificações automatizadas.
- Acrescentada configuração de limites de rede `xsdk_network_limits`.
- Acrescentado teste TCP com conexão não bloqueante, `poll()` e leitura de `SO_ERROR`.
- Acrescentados três patches propostos para `poll()` em `Common/Net/Resolve.cpp`, `Core/HLE/proAdhoc.cpp` e `Core/HLE/proAdhocServer.cpp`, mantendo o caminho original nas demais plataformas.
- Acrescentado teste de UDP com descritor 64 para validar o caminho de `poll()` acima do limite de `select()` do xSDK.
- Documentada a matriz real de subsistemas e os bloqueios de vídeo/GPU/CPU.
- Testes locais: CMake configurou, GCC 14 compilou com warnings como erro, CTest passou (2/2 executáveis), teste de rede passou com UDP/TCP e fd alto, e sanitizer ASan/UBSan passou (2/2).
- Validação dos patches: `git apply --numstat` nos três arquivos e `git apply --check` em fixtures de contexto correspondentes.

## v0.0.1-dev1

- Esqueleto inicial da máquina de estados de sessão e abstração de transporte.


## Revisão CMake (29/11/2026)

- O build host agora é o padrão do CMake raiz; `cmake -S . -B build` não termina mais em erro sem uma opção.
- O target xSDK valida que `xsdk.cmake` foi usado, que a arquitetura é PowerPC, que o compilador termina em `powerpc-xsdk-elf-gcc`, que `build/libxsdk.a` existe e que `xsdk_add_xex()` está disponível.
- O target segue o modelo do `samples/template` oficial do xSDK e define C17/GNU C explicitamente.
- `xsdk_add_xex` recebe nome e versão do título para o pacote `.xex`.
- O diagnóstico registra diretamente os códigos de retorno de `xsdk_net_link()` e `xsdk_net_address()`, sem depender de `errno`.
- Adicionado `scripts/build_xsdk.sh` para configurar e construir o alvo com caminhos validados.

A validação real do cross-toolchain ainda depende de um checkout do xSDK compilado e de `powerpc-xsdk-elf-gcc`, que não estão instalados neste ambiente.

## v0.0.1-dev3 — 29/11/2026

- Adicionada primeira camada isolada de mapeamento Xbox 360 -> PSP: A/B/X/Y, LB/RB, Start/Back, D-pad e analógico esquerdo.
- Adicionado mapeamento opcional do analógico direito para o D-pad PSP (câmera em Monster Hunter), ligado por padrão.
- Adicionadas opções internas de deadzone, inversão do eixo Y e gatilhos como L/R alternativos.
- Adicionada bateria host de testes automatizados para o mapeamento de controles.
- Adicionado alvo xSDK `mj360_controller_probe.xex`, com tela diagnóstica que lê `XamInputGetState()` e mostra os botões PSP resultantes.
- Adicionado script `scripts/build_xsdk_all.sh` para gerar os diagnósticos de rede e controle quando o toolchain xSDK real estiver disponível.
- A camada de controles ainda não foi integrada ao `Core/ControlMapper`/menu do PPSSPP; é uma implementação isolada para validar o mapeamento no hardware.
