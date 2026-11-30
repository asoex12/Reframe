# Bloqueios reais para o emulador completo

- **Fonte original:** esta sessão não conseguiu clonar `hrydgard/ppsspp` nem `xenosworks/xsdk`, porque o ambiente de execução não resolveu `github.com`. Os caminhos e APIs foram conferidos na documentação e nos arquivos públicos dos projetos.
- **Compilador alvo:** não há `powerpc-xsdk-elf-gcc` instalado neste ambiente.
- **CPU/JIT:** PPSSPP lista seu port de Xbox 360 como prova de conceito e documenta a ausência de um backend JIT PowerPC. Um build inicial teria de usar o interpretador, se a portabilidade endianness for concluída; desempenho real ainda precisa ser medido.
- **Endian:** Xbox 360 é PowerPC big-endian; o PPSSPP reconhece macros de endian do GCC em `Common/Swap.h`, mas a própria documentação de portabilidade ressalta que o projeto não foi validado em uma plataforma big-endian. Um audit de todas as leituras/escritas de memória e caminhos de CPU é obrigatório.
- **GPU:** Xenos precisa de backend de renderização específico. O xsdk expõe sua GPU diretamente, mas não é um backend OpenGL/Vulkan pronto para PPSSPP.
- **Teste físico:** ainda não há resultado de boot, áudio, controle, renderização ou multiplayer num console RGH/JTAG.

Não declarar o projeto como emulador funcional até esses itens passarem em testes reais.
