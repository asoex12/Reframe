# Relatório de testes — Majong PPSSPP 360 v0.0.1-dev3

Data: 29/11/2026 (horário local)

## Compilação host

- Compilador: GCC 14.2.0.
- Gerador: CMake 3.31.6 + Make.
- Flags: `-Wall -Wextra -Wpedantic -Werror` para C e C++.
- Resultado: build limpo em diretório novo, sem warnings.

## CTest (build final)

- `mj360_netprobe_host`: passou.
- `mj360_session_state`: passou (20 verificações da máquina de estados).
- `mj360_controller_map`: passou (18 verificações de mapeamento).
- Resultado: **3/3 testes passaram**.

## Controles

- A/B/X/Y -> Cross/Circle/Square/Triangle: PASSOU.
- LB/RB -> L/R; Start/Back -> Start/Select: PASSOU.
- D-pad físico em quatro direções: PASSOU.
- Deadzone e normalização do analógico esquerdo: PASSOU.
- Inversão do eixo Y: PASSOU.
- Analógico direito para D-pad/câmera: PASSOU; opção de desligar: PASSOU.
- Gatilhos como L/R alternativos, quando habilitado: PASSOU.
- Controlador desconectado ignora bits antigos: PASSOU.
- `src/controller_probe.c` passou em compilação sintática estrita contra headers de compatibilidade reduzidos, baseados nas assinaturas lidas do xSDK oficial. Isso valida sintaxe/uso das assinaturas, não link nem execução no console.

## Rede

- UDP loopback `sendto` / `recvfrom`: PASSOU.
- UDP loopback em descritor 64, com leitura via `poll()`: PASSOU.
- TCP loopback `connect` não bloqueante / `poll` / `SO_ERROR` / `accept` / `send` / `recv`: PASSOU.
- A bateria de rede deste pacote continua sendo um teste host POSIX; não prova XAM nem partidas PSP em rede.

## Sanitizers

Build limpo com AddressSanitizer e UndefinedBehaviorSanitizer.
- `ASAN_OPTIONS=detect_leaks=1 ctest ...`: **3/3 testes passaram**.

## Alvo Xbox 360 / XEX

O novo CMake `xsdk/controller_probe` segue o modelo oficial de título xSDK e usa `XamInputGetState`, `xsdk_gpu_*`, `xsdk_present_*` e `xsdk_text_*`. O título mostraria os botões PSP mapeados e os valores dos analógicos; LS+RS juntos encerram o teste.

**Não foi gerado `.xex` real nesta sessão.** Verificações do ambiente:
- `powerpc-xsdk-elf-gcc` não está instalado.
- O checkout do xSDK e `build/libxsdk.a` não estão presentes.
- Uma tentativa de conexão direta com `github.com` falhou por resolução DNS; por isso não foi possível baixar as fontes/toolchain.
- O projeto não deve renomear um binário host ELF para `.xex` nem distribuir placeholder.

## Limites do resultado

- O mapeador de controle e a tela diagnóstica não estão integrados ao `Core/ControlMapper` e ao menu do PPSSPP.
- Os três patches de rede ainda não foram compilados contra um checkout completo do PPSSPP.
- PPSSPP completo, backend de renderização Xenos/Vulkan, CPU/JIT PowerPC, endianness e áudio continuam sem integração.
- Nenhum jogo PSP foi executado neste projeto; a recomendação para futura prova de jogo está em `docs/CONTROLS.md`.
