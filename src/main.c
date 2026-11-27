/* ADR: reconstrução didática. Dados exclusivamente fictícios. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>

#define MAX_ALUNOS 1000
#define NOME 100
typedef struct { int id; char nome[NOME]; double nota; } Aluno;
static Aluno alunos[MAX_ALUNOS];
static size_t total;

static int inteiro(const char *s, int *v) {
    char *fim; errno=0; long n=strtol(s,&fim,10);
    if(errno || fim==s || *fim || n<1 || n>2147483647L) return 0;
    *v=(int)n; return 1;
}
static int nota_valida(const char *s,double *v) {
    char *fim; errno=0; double n=strtod(s,&fim);
    if(errno || fim==s || *fim || !isfinite(n) || n<0 || n>10) return 0;
    *v=n; return 1;
}
static int nome_valido(const char *s) {
    return *s && strlen(s)<NOME && !strpbrk(s,"\t\r\n");
}
static int buscar(int id) {
    for(size_t i=0;i<total;i++) if(alunos[i].id==id) return (int)i;
    return -1;
}
static int carregar(const char *arquivo) {
    FILE *f=fopen(arquivo,"r");
    if(!f) return errno==ENOENT;
    char linha[256];
    while(fgets(linha,sizeof linha,f)) {
        if(!strchr(linha,'\n') && !feof(f)) { fclose(f); return 0; }
        linha[strcspn(linha,"\r\n")]=0;
        char *nome=strchr(linha,'\t');
        if(!nome) { fclose(f); return 0; }
        *nome++=0;
        char *nota=strchr(nome,'\t');
        if(!nota) { fclose(f); return 0; }
        *nota++=0;
        int id; double valor;
        if(total>=MAX_ALUNOS || !inteiro(linha,&id) || buscar(id)>=0 ||
           !nome_valido(nome) || !nota_valida(nota,&valor)) { fclose(f); return 0; }
        alunos[total].id=id; strcpy(alunos[total].nome,nome); alunos[total++].nota=valor;
    }
    int ok=!ferror(f); if(fclose(f)) ok=0; return ok;
}
static int salvar(const char *arquivo) {
    char temporario[4096];
    int n=snprintf(temporario,sizeof temporario,"%s.tmp",arquivo);
    if(n<0 || (size_t)n>=sizeof temporario) return 0;
    FILE *f=fopen(temporario,"w"); if(!f) return 0;
    int ok=1;
    for(size_t i=0;i<total;i++)
        if(fprintf(f,"%d\t%s\t%.17g\n",alunos[i].id,alunos[i].nome,alunos[i].nota)<0) ok=0;
    if(fclose(f)) ok=0;
    if(!ok || rename(temporario,arquivo)!=0) { remove(temporario); return 0; }
    return 1;
}
static void exibir(const Aluno *a) { printf("%d\t%s\t%.2f\n",a->id,a->nome,a->nota); }
static int erro(const char *mensagem) { fprintf(stderr,"%s\n",mensagem); return EXIT_FAILURE; }
int main(int argc,char **argv) {
    if(argc<4) return erro("Uso: adr ARQUIVO admin|aluno listar|buscar|cadastrar|nota|remover [argumentos]");
    const char *arquivo=argv[1], *perfil=argv[2], *acao=argv[3];
    int admin=!strcmp(perfil,"admin");
    if(!admin && strcmp(perfil,"aluno")) return erro("Perfil invalido.");
    if(!carregar(arquivo)) return erro("Falha ao ler dados; arquivo preservado.");
    if(!strcmp(acao,"listar") && argc==4 && admin) {
        for(size_t i=0;i<total;i++) exibir(&alunos[i]);
        return EXIT_SUCCESS;
    }
    int id;
    if(argc<5 || !inteiro(argv[4],&id)) return erro("Identificador invalido.");
    int pos=buscar(id);
    if(!strcmp(acao,"buscar") && argc==5) {
        if(pos<0) return erro("Aluno nao encontrado.");
        exibir(&alunos[pos]); return EXIT_SUCCESS;
    }
    if(!admin) return erro("Operacao reservada ao administrador demonstrativo.");
    if(!strcmp(acao,"cadastrar") && argc==6) {
        if(pos>=0 || total>=MAX_ALUNOS || !nome_valido(argv[5])) return erro("Cadastro invalido.");
        alunos[total].id=id; strcpy(alunos[total].nome,argv[5]); alunos[total++].nota=0;
    } else if(!strcmp(acao,"nota") && argc==6) {
        double valor;
        if(pos<0 || !nota_valida(argv[5],&valor)) return erro("Aluno ou nota invalida.");
        alunos[pos].nota=valor;
    } else if(!strcmp(acao,"remover") && argc==5) {
        if(pos<0) return erro("Aluno nao encontrado.");
        alunos[pos]=alunos[--total];
    } else return erro("Comando invalido.");
    if(!salvar(arquivo)) return erro("Falha ao salvar dados.");
    puts("Operacao concluida."); return EXIT_SUCCESS;
}
