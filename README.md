🎓 Sistema de Gerenciamento de Notas em C
📌 Descrição

Este projeto é um Sistema de Gerenciamento de Notas de Alunos desenvolvido em linguagem C, com o objetivo de praticar conceitos fundamentais da programação estruturada.

O sistema permite cadastrar alunos, armazenar suas notas e realizar análises como média, maior e menor nota.

⚙️ Funcionalidades

✔️ Cadastrar alunos com matrícula e nota
✔️ Listar todos os alunos cadastrados
✔️ Calcular a média das notas
✔️ Identificar a maior nota
✔️ Identificar a menor nota
✔️ Buscar aluno por matrícula
✔️ Salvar dados em arquivo (notas_alunos.dat)
✔️ Carregar dados automaticamente ao iniciar

🧱 Estrutura de Dados

Cada aluno é representado pela seguinte estrutura:

typedef struct {
    int matricula;
    float nota;
} Aluno;
💾 Persistência de Dados

Os dados são armazenados em arquivo binário:

notas_alunos.dat
🔄 Funcionamento:
Ao iniciar o programa → dados são carregados automaticamente
Ao sair → o sistema pergunta se deseja salvar
Uso de:
fwrite() para gravação
fread() para leitura
▶️ Como Executar
🔧 Pré-requisitos
Compilador C (GCC recomendado)
💻 Compilação
gcc sistema_notas.c -o notas
▶️ Execução
./notas

(No Windows: notas.exe)

📋 Menu do Sistema
1. Adicionar novo aluno
2. Listar todos os alunos
3. Calcular média das notas
4. Encontrar maior nota
5. Encontrar menor nota
6. Buscar aluno por matrícula
7. Salvar dados
8. Sair
⚠️ Validações
Nota deve estar entre 0 e 10
Limite máximo de alunos: 100
Tratamento básico de erro ao abrir arquivos
🎯 Objetivo do Projeto

Este projeto foi desenvolvido para:

Praticar lógica de programação em C
Trabalhar com estruturas (struct)
Manipular arquivos binários
Criar sistemas simples baseados em menu
🚀 Possíveis Melhorias
Remover aluno
Editar nota
Ordenar alunos por nota
Interface gráfica (GUI)
Integração com banco de dados
Relatórios mais completos
👩‍💻 Autora

Esther Caetano
email: caetanoesther07@gmail.com
