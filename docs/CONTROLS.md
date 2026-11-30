# Controle Xbox 360 -> PSP

## Perfil inicial

| Controle Xbox 360 | Botão PSP | Uso esperado |
|---|---|---|
| A | Cross | Confirmar / ação principal |
| B | Circle | Voltar / ação secundária |
| X | Square | Ação PSP Square |
| Y | Triangle | Ação PSP Triangle |
| LB | L | Gatilho superior esquerdo PSP |
| RB | R | Gatilho superior direito PSP |
| Start | Start | Menu do jogo |
| Back | Select | Select |
| D-pad | D-pad PSP | Navegação digital |
| Analógico esquerdo | Analógico PSP | Movimento |
| Analógico direito | D-pad PSP | Câmera em jogos como Monster Hunter; ligado por padrão |

Os gatilhos analógicos LT/RT não substituem L/R no perfil padrão, para não duplicar botões sem necessidade. Há uma opção interna `triggers_as_shoulders` caso um jogo exija isso. A opção `invert_analog_y` e a deadzone também fazem parte da configuração interna.

## Tela diagnóstica

O alvo separado `mj360_controller_probe.xex` lê `XamInputGetState()` e mostra na tela quais botões PSP estão ativos, além dos valores normalizados do analógico. Segurar os cliques dos dois analógicos (LS + RS) encerra a tela diagnóstica. O diagnóstico não é o emulador e não carrega imagens PSP.

## Teste de jogo previsto

Primeiro, depois que a emulação e os gráficos estiverem integrados, testar uma cópia de Monster Hunter Freedom Unite (ULUS10391) que a pessoa tenha extraído do próprio UMD. É um bom teste de 3D, áudio, câmera, analógico, botões e depois Ad Hoc. A lista oficial de relatos do PPSSPP mostra Freedom Unite como compatível, mas isso não garante que o futuro port Xbox 360 já esteja compatível.

Antes do jogo, o primeiro boot deve ser uma pequena homebrew PSP/diagnóstica para validar inicialização, resolução e input, sem misturar falhas do jogo com falhas do emulador.

## Limite atual

Este mapa é a primeira camada de entrada isolada e uma tela de diagnóstico xSDK. Ainda não está conectado ao `Core/ControlMapper` nem à tela de configurações do PPSSPP. O remapeamento completo por menu e a gravação das preferências serão feitos durante a integração do frontend original.
