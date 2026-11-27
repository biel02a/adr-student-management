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

## Limitações

Os perfis são parâmetros de demonstração, não autenticação real nem controle de acesso seguro. A busca por identificador não garante privacidade. Use exclusivamente dados fictícios. Não há gerenciamento de atividades, credenciais, logs de auditoria ou acesso concorrente nesta versão. A substituição do arquivo via rename foi projetada para sistemas POSIX; Windows nativo não foi validado.

## Validação

Três testes automatizados foram preparados (CRUD, validação e dados corrompidos). A compilação e a execução ainda não foram verificadas nesta sessão.
