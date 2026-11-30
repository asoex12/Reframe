# Matriz de portabilidade — PPSSPP 360

Estado observado em 29/11/2026. “Existe” não significa “já está integrado neste projeto”.

| Subsistema | Peça disponível | Estado para este port |
|---|---|---|
| TCP/UDP/DNS | BSD sockets, DNS, `poll`, `fcntl(O_NONBLOCK)` e XAM no xsdk | diagnóstico host pronto; patches propostos de `poll` em `Resolve.cpp`, `proAdhoc.cpp` e `proAdhocServer.cpp`; falta build no alvo |
| Ad Hoc PSP | `sceNetAdhoc`, `proAdhoc`, matching e `aemu_postoffice` do PPSSPP oficial | protocolo existente será reutilizado; sem protocolo novo ou dependência Xbox Live; patches ainda não integrados |
| Áudio/controles | SDL3-xenon e APIs nativas do xsdk | bases existentes, ainda sem integração com PPSSPP |
| UI/vídeo SDL | SDL3-xenon | parcial: não inclui driver de vídeo, render ou GPU |
| GPU | xsdk GPU e vulkan4xenon | há GPU Xenos e um subconjunto Vulkan; compatibilidade com as chamadas/recursos exigidos pelo PPSSPP ainda não foi auditada |
| CPU PSP | núcleo de emulação PPSSPP | obstáculo grande: documentação oficial registra que o port Xbox 360 é prova de conceito e não há backend JIT PowerPC |
| Endianness | macros de endian do GCC já reconhecidas por `Common/Swap.h` | isso não prova que o restante do emulador seja big-endian-safe; exige auditoria e testes |
| Empacotamento | xsdk `xsdk_add_xex` / `elf2xex.py` | ferramenta existe; ainda não foi usada para construir o PPSSPP |

## Caminho provável de renderização

A SDL3-xenon não oferece vídeo/renderização. Há duas possibilidades que precisam de prova técnica antes de escolher:

1. integrar o backend Vulkan do PPSSPP ao subconjunto `vulkan4xenon`, incluindo a superfície/janela e os recursos Vulkan exigidos; ou
2. criar um frontend XSDK próprio e uma camada de renderização que conecte o pipeline gráfico do PPSSPP à GPU Xenos.

A opção 1 é a primeira a investigar porque já existe um backend Vulkan no PPSSPP e um subconjunto Vulkan no Xbox 360, mas não há garantia de compatibilidade. A opção 2 é mais invasiva.

## Próximos marcos de engenharia

1. Aplicar os três patches em `patches/` contra um checkout atual do PPSSPP e compilar os módulos de rede para XSDK.
2. Preparar o CMake para PowerPC big-endian + XSDK, começando por um build de núcleo sem interface gráfica.
3. Auditar endianness e confirmar se o interpretador do CPU PSP compila e roda no PPC.
4. Testar uma prova mínima de renderização com Xenos/vulkan4xenon.
5. Só então integrar frontend, controles, áudio e os módulos Ad Hoc do PPSSPP.
