# Build do diagnóstico Xbox 360 pelo GitHub Actions

O workflow está em `.github/workflows/build.yml`. Ele usa um runner Ubuntu hospedado pelo GitHub, mostra o espaço em disco, remove apenas alguns payloads opcionais conhecidos, instala as dependências do xSDK, compila o toolchain PowerPC e o runtime do xSDK, e por fim gera `mj360_netprobe.xex`.

## O que ele faz e o que não faz

- O artefato esperado é `mj360_netprobe.xex`, um diagnóstico de rede, não o emulador PPSSPP.
- O workflow não instala nem altera nada no Xbox.
- O workflow registra o commit do xSDK usado e o SHA-256 do XEX.
- O XEX produzido pelo xSDK é destinado a consoles RGH/JTAG que carregam homebrew não assinado; não funciona num Xbox 360 retail bloqueado.
- A execução no GitHub prova que a compilação e o empacotamento terminaram. A inicialização e o comportamento da rede ainda precisam ser testados no console real.

## Como usar pelo GitHub

1. Coloque o conteúdo deste projeto num repositório GitHub.
2. Mantenha o caminho `.github/workflows/build.yml` exatamente como está.
3. Abra a aba **Actions** do repositório.
4. Escolha **Build Xbox 360 diagnostic XEX** e use **Run workflow**.
5. Quando terminar, abra a execução e baixe o artefato `majong-ppsspp360-netprobe-xex`.

O workflow também roda automaticamente quando arquivos relevantes são alterados e enviados ao repositório.

## Espaço em disco

A documentação atual do xSDK pede cerca de 10 GB livres para construir o toolchain. O runner Ubuntu padrão do GitHub tem SSD de 14 GB; por isso o workflow mede o espaço, remove alguns diretórios opcionais específicos e mede novamente. Ele interrompe a execução se restarem menos de 9 GiB, em vez de continuar até falhar por falta de espaço. A quantidade real aparece no log `Check available disk for xSDK toolchain`.

Fontes:
- xSDK `docs/GETTING_STARTED.md`: requisitos de espaço e construção do toolchain.
- GitHub Actions `GitHub-hosted runners reference`: especificações dos runners.
