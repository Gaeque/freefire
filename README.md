Projeto: Ordenacao - Desafio Mestre
==================================

Conteúdo
-------
Arquivos no zip:
- main.c
- ordenacao.c
- ordenacao.h
- Makefile
- README.md

Descrição rápida
---------------
Programa interativo que permite:
- Cadastrar até 20 componentes (nome, tipo, prioridade).
- Escolher entre três algoritmos de ordenação:
  * Bubble sort por NOME
  * Insertion sort por TIPO
  * Selection sort por PRIORIDADE
- Medir número de comparações e tempo de execução (clock()).
- Executar busca binária por NOME (requer vetor ordenado por NOME).
- Mostrar lista de componentes.

Como compilar e executar no WSL (usando VS Code)
------------------------------------------------
1. Abra o WSL (Ubuntu) e navegue até a pasta onde você descompactou o projeto:
   cd /mnt/<drive>/<caminho>/ordenacao_mestre
   (ex: cd /mnt/c/Users/SeuUsuario/Downloads/ordenacao_mestre)

2. Compile:
   make

3. Execute:
   ./ordenacao

Usando VS Code com WSL
----------------------
1. Abra o VS Code.
2. Instale a extensão "Remote - WSL" se ainda não tiver.
3. No VS Code pressione Ctrl+Shift+P -> ">Remote-WSL: New Window" ou abra a pasta do projeto via "Remote Explorer".
4. No terminal integrado do VS Code (que já estará no ambiente WSL) execute `make` e depois `./ordenacao`.

Observações
----------
- Strings são lidas com fgets e tratadas para remover newline.
- Contadores de comparações usam long long para evitar overflow em grandes contagens.
- Tempo medido com clock() e convertido para segundos.
- Código modularizado para facilitar manutenção e estudos.
