# Rede: integração PPSSPP ↔ xsdk

## Decisão técnica

A documentação atual do `xsdk` declara uma implementação BSD sockets sobre XAM: TCP/UDP IPv4, `connect`, `bind`, `listen`, `accept`, `send/recv`, `sendto/recvfrom`, `poll`, `select`, `fcntl(O_NONBLOCK)` e `getaddrinfo` por DNS. Assim, o port deve manter o modelo POSIX esperado pelo PPSSPP e usar a camada de sockets do sistema, em vez de inventar um protocolo proprietário.

O suporte Ad Hoc do PPSSPP permanece a autoridade do protocolo PSP. Os componentes relevantes são:

- `Core/HLE/sceNetAdhoc.cpp`
- `Core/HLE/proAdhoc.cpp/.h`
- `Core/HLE/sceNetAdhocMatching.cpp`
- `Core/HLE/proAdhocServer.cpp`
- `ext/aemu_postoffice/`

O relay `aemu_postoffice` é parte do caminho existente de multiplayer pela internet. Nenhuma autenticação Xbox Live foi incluída nesta arquitetura; a dependência de rede é conectividade IP normal, DNS e acesso aos servidores de sala/relay configurados.

## Limitações documentadas no xsdk que o port precisa respeitar

1. `getsockopt(SO_ERROR)` funciona, mas o XAM não informa a causa específica da falha: uma conexão não bloqueante recusada retorna `POLLERR` e `SO_ERROR=EIO`.
2. `select()` tem `fd_set` de 64 descritores; use `poll()` quando houver descritores >= 64.
3. `poll()` aceita até 64 sockets por chamada.
4. Um socket não pode fazer `bind()` em `127.0.0.1`; um listener em `0.0.0.0` aceita conexões direcionadas a loopback.
5. Os limites padrão do XAM são 32 sockets TCP, 8 UDP e buffers de 16 KB. `xsdk_network_limits` pode elevar os limites a até 232 sockets de cada tipo e buffers de até 63 KB.
6. Os sockets só alcançam LAN/internet quando criados como sockets inseguros pela implementação xsdk, que é o comportamento documentado da própria API.

## Patches preparados para o PPSSPP oficial

Os patches `0001`, `0002` e `0003` em `patches/` fazem a adaptação condicional a `PPSSPP_XBOX360` nos três caminhos de espera de socket encontrados na auditoria:

- `Common/Net/Resolve.cpp`: espera por conexão TCP não bloqueante via `poll()` e consulta `SO_ERROR`, somente quando `connect()` retorna `EINPROGRESS`.
- `Core/HLE/proAdhoc.cpp`: substitui `IsSocketReady()` por `poll()` no Xbox 360 e mantém `select()` nos demais alvos.
- `Core/HLE/proAdhocServer.cpp`: usa `poll()` com o listener e até 63 clientes no conjunto de espera; todos os clientes continuam sendo varridos a cada ciclo, então os demais são revisitados no máximo após o timeout de 50 ms.

Os patches são propostas ainda não aplicadas ao checkout integral. Nesta sessão, a sintaxe foi validada e cada patch foi conferido com `git apply --check` contra fixtures criadas a partir dos trechos correspondentes do código público atual; isso não substitui compilar o PPSSPP real com o toolchain xsdk.

## Próximas validações necessárias

1. Aplicar os patches num checkout integral do PPSSPP e compilar os módulos modificados para PowerPC/XSDK.
2. Confirmar que `getifaddrs`, DNS, TCP/UDP e a configuração `xsdk_network_limits` funcionam no console real.
3. Executar testes PDP/PTP, matching e relay entre dois consoles ou console e cliente compatível.
4. Confirmar que os pacotes Ad Hoc continuam inalterados e que nenhuma dependência Xbox Live foi introduzida.

Este pacote contém testes host de UDP/TCP e um alvo diagnóstico `xsdk` para gerar um `.xex` quando o toolchain estiver disponível. Ainda não contém a integração compilada dos módulos PPSSPP.
