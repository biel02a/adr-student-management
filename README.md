# ADR — Gerenciamento de Alunos

Reconstrução de portfólio com assistência de IA, baseada no escopo acadêmico registrado. Não corresponde ao código original.

## Funcionalidades

- Cadastro, busca, listagem e remoção de alunos.
- Atualização de nota entre 0 e 10.
- Persistência em arquivo TSV e validação de registros.
- Perfis demonstrativos de administrador e aluno.

## Execução

Requer GCC e, para os testes, Python 3. Em Linux ou WSL:

```bash
gcc -std=c11 -Wall -Wextra -Werror src/main.c -o adr
./adr alunos.tsv admin cadastrar 1 "Aluno Exemplo"
./adr alunos.tsv admin nota 1 8.5
./adr alunos.tsv aluno buscar 1
./adr alunos.tsv admin listar
python3 -m unittest discover -s tests -v
```

## Comandos

O formato é `./adr ARQUIVO PERFIL COMANDO [argumentos]`.

| Comando | Argumentos | Perfil |
| --- | --- | --- |
| `cadastrar` | ID e nome | admin |
| `nota` | ID e nota de 0 a 10 | admin |
| `remover` | ID | admin |
| `listar` | nenhum | admin |
| `buscar` | ID | admin ou aluno |

A busca mostra ID, nome e nota, separados por tabulação:

```text
1	Aluno Exemplo	8.50
```

O arquivo é criado no primeiro cadastro e guarda até 1000 alunos, um por linha. Todo aluno começa com nota 0.

## Estrutura

- `src/main.c`: validação, comandos e leitura e gravação do arquivo.
- `tests/test_adr.py`: compila o programa e testa o fluxo completo.

## Limitações

Os perfis são parâmetros de demonstração, não autenticação real nem controle de acesso seguro. A busca por identificador não garante privacidade. Use exclusivamente dados fictícios. Não há gerenciamento de atividades, credenciais, logs de auditoria ou acesso concorrente nesta versão. A substituição do arquivo via rename foi projetada para sistemas POSIX; Windows nativo não foi validado.

## Validação

Compilação com GCC e três testes passaram em Linux: fluxo de cadastro/notas/remoção, entradas inválidas e tratamento de arquivo corrompido.
