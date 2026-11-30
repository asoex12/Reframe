# Majong PPSSPP 360 — v0.0.1 (dev3)

**Estado:** desenvolvimento inicial (dev3). Esta entrega acrescenta um diagnóstico de sockets compatíveis com o `xsdk`, uma primeira camada de mapeamento do controle Xbox 360 para PSP e uma tela de teste destinada ao console, além de testes executáveis no computador de desenvolvimento.

> Isto ainda NÃO é o emulador PPSSPP, não gera um `.xex` nesta sessão e não foi testado num Xbox 360 físico. Não é para copiar para o console como se fosse um jogo pronto.

## O que esta etapa faz

- Exercita UDP e TCP com sockets BSD/POSIX, a mesma interface de rede que o `xsdk` oferece.
- Testa `poll()` num descritor acima de 63, que é o caso que exige adaptação em relação ao `select()`.
- Consulta o estado do link e o endereço IPv4 por `xsdk_net_link()` e `xsdk_net_address()`.
- Aumenta os limites de sockets/buffers antes do arranque da rede, usando `XsdkNetworkLimits`.
- Registra resultados em `game:\<titulo>.log` quando compilado como título `xsdk`.
- Mantém a máquina de estados da sessão Ad Hoc independente do transporte.
- Permite compilar e executar testes de UDP/TCP local e da máquina de estados no host com CMake/CTest.

## Teste local (host)

```sh
cmake -S . -B build-host
cmake --build build-host --parallel
ctest --test-dir build-host --output-on-failure
```

O teste local valida a lógica de sockets no sistema host. **Não valida** ABI PowerPC, XAM, Xenos, nem o binário `.xex`. A raiz do projeto é o harness host; o alvo Xbox está separado em `xsdk/netprobe`. Veja [`docs/CMAKE_AUDIT.md`](docs/CMAKE_AUDIT.md) para a auditoria do CMake.

## Build do diagnóstico para Xbox 360 (quando o SDK estiver instalado)

Requisitos: Linux ou Windows com WSL2, `xsdk` clonado, toolchain `powerpc-xsdk-elf` instalado, e console RGH/JTAG para o teste físico. A documentação oficial do `xsdk` informa cerca de 10 GB livres para construir seu toolchain.

Exemplo, ajustando os caminhos:

```sh
# Primeiro, no checkout do xsdk, construa o SDK (uma vez):
make -C "$HOME/xsdk" -j"$(nproc)"

# Depois, configure e construa este diagnóstico:
scripts/build_xsdk.sh "$HOME/xsdk" "$HOME/xsdk-gcc" "$PWD/build-xbox"
```

O título esperado é `build-xbox/mj360_netprobe.xex`. O nome final exato depende da função `xsdk_add_xex()` instalada no checkout do SDK.

## Relação com o PPSSPP real

O código-fonte oficial atual do PPSSPP foi auditado nos pontos de espera por sockets. A entrega inclui três patches propostos e condicionais a `PPSSPP_XBOX360`: `Common/Net/Resolve.cpp`, `Core/HLE/proAdhoc.cpp` e `Core/HLE/proAdhocServer.cpp`. Eles preservam o caminho original nas outras plataformas e usam `poll()` no alvo Xbox 360. Os patches ainda não foram aplicados nem compilados contra um checkout integral do PPSSPP nesta sessão; os contextos foram validados separadamente e a sintaxe dos patches foi verificada.

A implementação de protocolo Ad Hoc continua sendo a do PPSSPP: `sceNetAdhoc`, `proAdhoc`, `sceNetAdhocMatching` e `ext/aemu_postoffice`. Nenhum protocolo PSP novo nem autenticação Xbox Live foi criado. Esta entrega é a camada inicial de compatibilidade de sockets, não a integração completa desses módulos.

## Status de validação desta entrega

| Verificação | Resultado |
|---|---|
| Configuração CMake host (padrão, sem opção especial) | PASSOU |
| Compilação host com `-Wall -Wextra -Wpedantic -Werror` | PASSOU |
| Testes UDP localhost (`sendto` / `recvfrom`) | PASSOU |
| Teste `poll()` com descritor 64 (limite `FD_SETSIZE=64` do xsdk) | PASSOU no host |
| Testes TCP localhost (`connect` não bloqueante / `poll` / `SO_ERROR` / `accept` / troca de dados) | PASSOU |
| CTest (dev3) | 3/3 executáveis passaram: rede, máquina de estados (20 verificações) e mapeador de controles (18 verificações) |
| Repetição manual de rede | 5/5 execuções passaram |
| Validação sintática dos três patches (`git apply --numstat`) | PASSOU |
| `git apply --check` em fixtures com os trechos-fonte correspondentes | PASSOU |
| Guardas CMake para toolchain/arquitetura/libxsdk.a | PASSARAM em ensaio com toolchain simulado; também rejeitou ausência do toolchain |
| Hook `xsdk_add_xex()` | PASSOU no ensaio CMake simulado, que só criou placeholder vazio; não é XEX válido |
| Compilação PowerPC/xSDK | não executada: toolchain ausente neste ambiente |
| Inicialização no Xbox 360 | não executada |
| PPSSPP completo / jogos PSP | ainda não integrado |

## Controles Xbox 360

O perfil inicial e a tela diagnóstica estão documentados em [`docs/CONTROLS.md`](docs/CONTROLS.md). A camada nova traduz entradas XAM para botões lógicos PSP e oferece deadzone, inversão de Y, uso do analógico direito como D-pad e gatilhos como L/R alternativos. Ela ainda não foi ligada ao menu `Core/ControlMapper` do PPSSPP.

O novo alvo `xsdk/controller_probe` gera `mj360_controller_probe.xex` quando compilado com o xSDK real. Para tentar compilar os dois títulos de diagnóstico (rede e controle), use `scripts/build_xsdk_all.sh <xsdk-checkout> <xsdk-toolchain-prefix> [build-root]`. Isso exige o xSDK e seu toolchain PowerPC já preparados; esta entrega não contém os binários `.xex`.

O teste de jogo previsto para depois da integração do emulador é Monster Hunter Freedom Unite (ULUS10391), a partir de uma cópia própria do UMD. Antes dele, o primeiro teste de boot do emulador deve ser uma homebrew PSP pequena.


## Relatório dev3

Veja [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md) para a matriz atual. Nesta revisão, o mapeador de controles passou 18 verificações e o CTest passou 3/3. O arquivo `mj360_controller_probe.xex` é apenas o alvo de diagnóstico que deverá ser compilado pelo xSDK; **nenhum XEX real foi gerado nesta sessão**.

## Build pelo GitHub Actions

O workflow `.github/workflows/build.yml` automatiza a preparação do xSDK e tenta gerar `mj360_netprobe.xex` em um runner Ubuntu. Consulte `docs/GITHUB_ACTIONS_BUILD.md` para os passos e limitações. Esse XEX é apenas um diagnóstico de rede, ainda não é o emulador PPSSPP.
