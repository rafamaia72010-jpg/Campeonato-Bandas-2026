====Campeonato de Bandas e Fanfarras 2026====

Integrantes:
Rafaela Maia
Rafael Ribeiro

Descrição do sistema:

O Campeonato de Bandas e Fanfarras 2026 é um sistema desenvolvido em linguagem C para auxiliar no gerenciamento de um campeonato de bandas e fanfarras.
O programa permite cadastrar e administrar bandas/fanfarras e seus integrantes, registrar as notas das apresentações e exibir a classificação das bandas. A classificação é organizada pela combinação da categoria musical com a categoria etária.
Os dados são armazenados em arquivos de texto, permitindo que os cadastros e as pontuações sejam recuperados quando o programa for executado novamente.
Como compilar e executar
Ambiente
O projeto utiliza a linguagem C e foi preparado para compilação com o GCC, seguindo o padrão C11. Pode ser executado em um terminal ou em um ambiente/IDE que ofereça suporte ao GCC e permita compilar vários arquivos `.c` no mesmo projeto.
Compilação
Deixe todos os arquivos `.c` e `.h` na mesma pasta e execute no terminal:
```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c menu.c bandas.c integrantes.c pontuacoes.c -o campeonato
```
Execução:
No Windows, execute:
```bash
campeonato.exe
```
No Linux ou macOS, execute:
```bash
./campeonato
```
O menu principal será apresentado. Escolha a opção desejada digitando o número correspondente. Para encerrar o programa, escolha `0`.
Módulos do projeto
Arquivo	Responsabilidade
`main.c`	Inicializa as configurações de localidade e chama a função que executa o menu principal.
`menu.c`	Controla o menu, mantém os vetores e contadores durante a execução, carrega os dados ao iniciar e encaminha cada opção para a função correspondente.
`menu.h`	Declara a função responsável por executar o menu.
`estruturas.h`	Define as estruturas (`struct`) utilizadas para representar bandas, integrantes e pontuações.
`bandas.c`	Implementa o cadastro, a listagem, a busca, a alteração, a exclusão, o carregamento e o salvamento das bandas. Também atualiza a quantidade de integrantes vinculados a cada banda.
`bandas.h`	Declara as funções do módulo de bandas.
`integrantes.c`	Implementa o cadastro, a listagem, a busca, a alteração, a exclusão, o carregamento e o salvamento dos integrantes.
`integrantes.h`	Declara as funções do módulo de integrantes.
`pontuacoes.c`	Implementa o registro e o salvamento das notas, o cálculo da pontuação total e a classificação das bandas, incluindo os critérios de desempate.
`pontuacoes.h`	Declara as funções do módulo de pontuações.
Os arquivos de cabeçalho (`.h`) possuem include guards para evitar inclusões duplicadas.
Principais structs utilizadas
As estruturas estão definidas em `estruturas.h`.
`struct Banda`
Armazena os dados de cada banda/fanfarra:
`identificacao`: número identificador da banda;
`nome`: nome da banda;
`cidade`: cidade de origem;
`categoriaMusical`: categoria musical;
`categoriaEtaria`: categoria etária;
`numeroIntegrantes`: quantidade de integrantes cadastrados e vinculados à banda, calculada pelo sistema.
`struct Integrantes`
Armazena os dados de cada integrante:
`identificacao`: identificador individual gerado automaticamente pelo sistema;
`nome`: nome do integrante;
`idade`: idade;
`instrumento`: instrumento tocado;
`identificacaoBanda`: identificação da banda à qual o integrante está vinculado.
`struct Pontuacao`
Armazena as notas de uma banda:
`identificacaoBanda`: identificação da banda avaliada;
`musicalidade`, `marcha`, `sincronismo`, `apresentacaoVisual` e `tecnica`: notas dos cinco critérios de avaliação;
`total`: soma das cinco notas.
Principais funções
Menu (`menu.c`)
`executarMenu()`: carrega os dados salvos, apresenta o menu e chama as funções de acordo com a opção escolhida.
Bandas (`bandas.c`)
`cadastrarBanda()`: cadastra uma banda e valida sua identificação e seus campos de texto.
`listarBandas()`: mostra as bandas cadastradas.
`buscarBanda()`: localiza uma banda pela identificação.
`alterarBanda()`: permite alterar os dados de uma banda.
`excluirBanda()`: exclui uma banda quando não existem integrantes ou pontuações vinculados a ela.
`carregarBandas()` e `salvarBandas()`: recuperam e gravam os dados em `bandas.txt`.
`atualizarNumeroIntegrantes()`: recalcula a quantidade de integrantes vinculados a cada banda.
Integrantes (`integrantes.c`)
`cadastrarIntegrante()`: cadastra um integrante e vincula seu registro a uma banda existente.
`listarIntegrantes()`: mostra os integrantes cadastrados.
`buscarIntegrante()`: localiza um integrante pela identificação individual.
`alterarIntegrante()`: altera os dados de um integrante.
`excluirIntegrante()`: remove um integrante pela identificação individual.
`carregarIntegrantes()` e `salvarIntegrantes()`: recuperam e gravam os dados em `integrantes.txt`.
Pontuações (`pontuacoes.c`)
`registrarPontuacao()`: registra as cinco notas de uma banda e calcula o total.
`exibirClassificacao()`: organiza e apresenta a classificação dentro de cada combinação de categoria musical e categoria etária.
`carregarPontuacoes()` e `salvarPontuacoes()`: recuperam e gravam as notas em `pontuacoes.txt`.
Arquivos utilizados para armazenamento
O sistema utiliza arquivos de texto (`.txt`) e os cria ou atualiza na pasta em que o programa é executado:
Arquivo	Dados armazenados
`bandas.txt`	Identificação, nome, cidade, categoria musical, categoria etária e quantidade de integrantes de cada banda.
`integrantes.txt`	Identificação individual, nome, idade, instrumento e identificação da banda vinculada.
`pontuacoes.txt`	Identificação da banda, notas de musicalidade, marcha, sincronismo, apresentação visual e técnica, além da pontuação total.
Os campos são gravados em uma linha por registro e separados por ponto e vírgula (`;`). Por isso, o sistema não permite que os campos de texto cadastrados contenham esse caractere.
Arquivos de exemplo para a entrega: depois de executar o programa e cadastrar dados fictícios para demonstração, mantenha os três arquivos `.txt` gerados na pasta do projeto e envie-os ao repositório, conforme a orientação da Sprint 3. Não inclua dados pessoais reais sem autorização.
Regras de negócio implementadas
Cada banda deve possuir uma identificação positiva e única.
Uma banda deve ter nome, cidade, categoria musical e categoria etária preenchidos.
O cadastro de um integrante exige que já exista pelo menos uma banda cadastrada.
Cada integrante recebe uma identificação individual automática. Assim, integrantes com nomes iguais podem ser diferenciados nas operações de busca, alteração e exclusão.
A idade do integrante deve ser maior que zero, e o integrante deve estar vinculado a uma banda existente.
A quantidade de integrantes de cada banda é calculada pelo sistema a partir dos integrantes vinculados, não sendo informada manualmente.
Uma banda não pode ser excluída enquanto possuir integrantes vinculados ou uma pontuação registrada.
Cada banda pode receber apenas um registro de pontuação.
Cada critério de avaliação recebe uma nota de `0` a `10`: Musicalidade, Marcha, Sincronismo, Apresentação visual e Técnica. A pontuação total é a soma dessas cinco notas e pode chegar a 50 pontos.
A classificação é separada pela combinação de categoria musical e categoria etária.
Em caso de empate na pontuação total, o primeiro critério de desempate é a maior nota em Técnica. Se continuar empatado, é considerada a maior nota em Musicalidade. Se os três valores forem iguais, as bandas permanecem empatadas.
O sistema utiliza vetores com capacidade de até 100 registros para bandas, integrantes e pontuações.
Principais decisões tomadas durante o desenvolvimento
O sistema foi dividido em módulos para separar o menu, o gerenciamento de bandas, o gerenciamento de integrantes e o processamento das pontuações.
Foram utilizadas `structs` para agrupar os dados relacionados a cada tipo de registro.
Os dados são armazenados em arquivos `.txt`, sem utilização de banco de dados, conforme a proposta do trabalho.
As bandas e os integrantes possuem identificações próprias para facilitar os vínculos e evitar ambiguidades em buscas e alterações.
A classificação considera duas categorias em conjunto: a musical e a etária. Dessa forma, bandas só concorrem entre si quando pertencem ao mesmo grupo.
A pontuação total é usada como classificação principal, com Técnica e Musicalidade como critérios de desempate, nessa ordem.
A exclusão de uma banda é bloqueada quando existem registros dependentes dela, evitando vínculos inválidos.
Registro do uso de ferramentas de IA
Foi utilizado o ChatGPT (OpenAI) como ferramenta de apoio durante o desenvolvimento do projeto. A ferramenta foi utilizada para esclarecer dúvidas sobre linguagem C, auxiliar na identificação e correção de erros, sugerir melhorias na organização e validação do código, apoiar a revisão dos módulos e ajudar na elaboração da documentação.
As sugestões foram analisadas e adaptadas ao funcionamento e aos requisitos do trabalho. O grupo realizou testes no programa e deve estar preparado para explicar as estruturas, funções e regras implementadas durante a apresentação.
