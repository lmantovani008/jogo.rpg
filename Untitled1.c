#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <string.h>

#define TAM 7
#define MONSTROS 10
#define QNTD_MAPAS 3

char mapa[QNTD_MAPAS][TAM][TAM];
char nomeJogador[50] = "An\xC3\xB4nimo";

const int monstrosPorFase[QNTD_MAPAS] = {3, 5, 10};

const char bancoDeMapas[QNTD_MAPAS][TAM][TAM] = {
{
{'H','.','P','.','.','.','.'},
{'.','.','P','.','P','P','.'},
{'P','.','.','.','.','P','.'},
{'P','P','P','P','.','P','.'},
{'.','.','.','P','.','.','.'},
{'.','P','.','.','.','P','.'},
{'.','.','.','.','.','P','E'}
},
{
{'H','.','.','P','.','.','.'},
{'.','.','.','P','.','.','.'},
{'P','P','.','P','.','P','P'},
{'.','.','.','.','.','.','.'},
{'P','P','.','P','.','P','P'},
{'.','.','.','P','.','.','.'},
{'.','.','.','P','.','.','E'}
},
{
{'H','.','.','.','.','.','.'},
{'.','P','.','P','.','P','.'},
{'.','.','.','.','.','.','.'},
{'.','P','.','P','.','P','.'},
{'.','.','.','.','.','.','.'},
{'.','P','.','P','.','P','.'},
{'.','.','.','.','.','.','E'}
}
};

struct sistema {
int vida, posx, posy;
int ativo;
} heroi, monstros[MONSTROS], boss;

int temChave = 0;
int totalMovimentos = 0;
int monstrosDerrotados = 0;
int fase = 0;
int bonusDano = 0;
int armadura = 0;
int vidaMaxima = 40;

void gotoxy(int x, int y) {
COORD c;
c.X = x - 1;
c.Y = y - 1;
SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void moldura(int linhaInicial, int linhaFinal, int colunaInicial, int colunaFinal, int tipo) {
int l, c;
const char* borda[2][6] = {
{"\xE2\x95\x90", "\xE2\x95\x91", "\xE2\x95\x94", "\xE2\x95\x97", "\xE2\x95\x9A", "\xE2\x95\x9D"},
{"\xE2\x94\x80", "\xE2\x94\x82", "\xE2\x94\x8C", "\xE2\x94\x90", "\xE2\x94\x94", "\xE2\x94\x98"}
};

for (c = colunaInicial + 1; c <= colunaFinal - 1; c++) {
gotoxy(c, linhaInicial); printf("%s", borda[tipo][0]);
gotoxy(c, linhaFinal); printf("%s", borda[tipo][0]);
}
for (l = linhaInicial + 1; l <= linhaFinal - 1; l++) {
gotoxy(colunaInicial, l); printf("%s", borda[tipo][1]);
gotoxy(colunaFinal, l); printf("%s", borda[tipo][1]);
}
gotoxy(colunaInicial, linhaInicial); printf("%s", borda[tipo][2]);
gotoxy(colunaFinal, linhaInicial); printf("%s", borda[tipo][3]);
gotoxy(colunaInicial, linhaFinal); printf("%s", borda[tipo][4]);
gotoxy(colunaFinal, linhaFinal); printf("%s", borda[tipo][5]);
}

void inicializarMapa() {
memcpy(mapa, bancoDeMapas, sizeof(mapa));

int m;
for (m = 0; m < MONSTROS; m++) {
monstros[m].ativo = 0;
}
boss.ativo = 0;
}

int contarMonstrosAoRedor(int x, int y) {
int i, j, m;
int contador = 0;

for (i = -1; i <= 1; i++) {
for (j = -1; j <= 1; j++) {
int proxX = x + i;
int proxY = y + j;

if (proxX >= 0 && proxX < TAM && proxY >= 0 && proxY < TAM) {
for (m = 0; m < monstrosPorFase[fase]; m++) {
if (monstros[m].ativo && monstros[m].posx == proxX && monstros[m].posy == proxY) {
contador++;
}
}
if (boss.ativo && boss.posx == proxX && boss.posy == proxY) {
contador++;
}
}
}
}
return contador;
}

int estaPertoDoHeroi(int x, int y) {
return (abs(x - heroi.posx) <= 1 && abs(y - heroi.posy) <= 1);
}

void mostrar_mapa() {
int l, c, au;
au = (80 - TAM - 2) / 2;

moldura(1, 23, 1, 80, 0);
moldura(9, 17, au, au + TAM + 1, 1);

for (l = 0; l < TAM; l++) {
for (c = 0; c < TAM; c++) {
gotoxy(au + 1 + c, 10 + l);

if (mapa[fase][l][c] == 'M' || mapa[fase][l][c] == 'B') {
if (estaPertoDoHeroi(l, c)) {
printf("%c", mapa[fase][l][c]);
} else {
printf(" ");
}
} else
if(mapa[fase][l][c]=='P'){
printf("\xE2\x96\x88");
}
else
if(mapa[fase][l][c]=='.'){
printf(" ");
}
else
if(mapa[fase][l][c]=='E'){
printf("\xE2\x86\x92");
}
else
printf("%c", mapa[fase][l][c]);
}
}

gotoxy(4, 19);
printf("Her\xC3\xB3i: %.10s | Fase: %d/%d | HP: %2d | Chave: %s",
nomeJogador, fase + 1, QNTD_MAPAS, heroi.vida, temChave ? "SIM" : "N\xC3\x83O");
gotoxy(4, 20);
printf("Movs: %d | Kills: %d | Arm: %d", totalMovimentos, monstrosDerrotados, armadura);
}

void Spawn(int qntd) {
int x, y, cont;

for (cont = 0; cont < qntd; cont++) {
x = rand() % TAM;
y = rand() % TAM;

if (mapa[fase][x][y] == '.' && !(x == 0 && y == 0)) {
mapa[fase][x][y] = 'M';
monstros[cont].posx = x;
monstros[cont].posy = y;
monstros[cont].vida = 10;
monstros[cont].ativo = 1;
} else {
cont--;
}
}

int bossSpawnado = 0;
while (!bossSpawnado) {
x = rand() % TAM;
y = rand() % TAM;
if (mapa[fase][x][y] == '.' && !(x == 0 && y == 0)) {
mapa[fase][x][y] = 'B';
boss.posx = x;
boss.posy = y;
boss.vida = 45;
boss.ativo = 1;
bossSpawnado = 1;
}
}
}

void mensagem(int col, int lin, char* mens) {
gotoxy(col, lin);
printf("%s", mens);
int x;
for (x = (int)strlen(mens); x <= 60; x++) {
printf(" ");
}
}

void salvarResultado(char* status, char* nome) {
FILE *arquivo = fopen("historico_jogo.txt", "a");
if (arquivo == NULL) return;
fprintf(arquivo, "Jogador: %s | Resultado: %s | Movimentos: %d | Kills: %d\n", nome, status, totalMovimentos, monstrosDerrotados);
fclose(arquivo);
}

void exibirHistorico() {
system("cls");
moldura(1, 23, 1, 80, 0);
gotoxy(25, 3);
printf("=== HIST\xC3\x93RICO DE MOVIMENTOS ===");

FILE *arquivo = fopen("historico_jogo.txt", "r");
if (arquivo == NULL) {
gotoxy(15, 10);
printf("Nenhum registro encontrado. Jogue a primeira partida!");
} else {
char linha[150];
int linhaConsole = 6;
while (fgets(linha, sizeof(linha), arquivo) != NULL && linhaConsole <= 20) {
gotoxy(4, linhaConsole);
linha[strcspn(linha, "\n")] = 0;
printf("%s", linha);
linhaConsole++;
}
fclose(arquivo);
}
gotoxy(18, 22); printf("Pressione qualquer tecla para voltar...");
getch();
}

void rolarDados(int m, int ehBoss) {
if (ehBoss) {
boss.vida -= (6 + bonusDano);
if (boss.vida > 0){
int dano = 6;

if (armadura > 0)
{
if (dano <= armadura)
{
armadura -= dano;
dano = 0;
}
else
{
dano -= armadura;
armadura = 0;
}
}

heroi.vida -= dano;
}
} else {
monstros[m].vida -= (6 + bonusDano);
if (monstros[m].vida > 0){
int dano = 4;

if (armadura > 0)
{
if (dano <= armadura)
{
armadura -= dano;
dano = 0;
}
else
{
dano -= armadura;
armadura = 0;
}
}

heroi.vida -= dano;
}
}

gotoxy(4, 21);
if (ehBoss) printf("Batalha! HP do Boss: %d/45 | Seu HP: %d ", boss.vida, heroi.vida);
else printf("Batalha! HP do Monstro: %d | Seu HP: %d ", monstros[m].vida, heroi.vida);
}

void dropBoss()
{
if (fase == 0)
{
bonusDano += 2;
heroi.vida += 10;

if (heroi.vida > vidaMaxima)
heroi.vida = vidaMaxima;

mensagem(4,22, "ITEM: Espada Lendaria (+2 dano)");
}
else if (fase == 1)
{
vidaMaxima += 20;
heroi.vida = vidaMaxima;

mensagem(4,22, "ITEM: Pocao do Campeao (+20 HP Max)");
}
else if (fase == 2)
{
armadura = 25;

mensagem(4,22, "ITEM: Armadura Medieval (+25 Armadura)");
}
}

int briga(int x, int y) {
int m;

if (boss.ativo && boss.posx == x && boss.posy == y) {
rolarDados(0, 1);
if (boss.vida <= 0) {
boss.ativo = 0;
temChave = 1;
heroi.vida += 7;
if (heroi.vida > vidaMaxima) heroi.vida = vidaMaxima;
monstrosDerrotados++;
dropBoss();
mensagem(4, 21, "Boss derrotado! Chave obtida e +7 HP!");
mapa[fase][x][y] = '.';
return 1;
}
} else {
for (m = 0; m < monstrosPorFase[fase]; m++) {
if (monstros[m].ativo && monstros[m].posx == x && monstros[m].posy == y) {
rolarDados(m, 0);
if (monstros[m].vida <= 0) {
monstros[m].ativo = 0;
heroi.vida += 7;
if (heroi.vida > vidaMaxima) heroi.vida = vidaMaxima;
monstrosDerrotados++;
mensagem(4, 21, "Monstro derrotado! Recuperou +7 HP!");
mapa[fase][x][y] = '.';
return 1;
}
}
}
}

if (heroi.vida <= 0) {
mensagem(4, 21, "Voc\xC3\xAA morreu em combate! F de pagar respeito.");
return 0;
}
return 1;
}

int movi(char letra) {
    int vivo = 1;
    int proxX = heroi.posx;
    int proxY = heroi.posy;
    int m;

    if (letra == 's' || letra == 'S' || letra == 80) proxX++;
    else if (letra == 'w' || letra == 'W' || letra == 72) proxX--;
    else if (letra == 'a' || letra == 'A' || letra == 75) proxY--;
    else if (letra == 'd' || letra == 'D' || letra == 77) proxY++;
    else return vivo;

    if (proxX >= 0 && proxX < TAM && proxY >= 0 && proxY < TAM) {
        if (mapa[fase][proxX][proxY] == 'P') {
            mensagem(4, 21, "Obst\xC3\xA1culo! Uma parede bloqueia seu caminho.");
            return vivo;
        }

        if (mapa[fase][proxX][proxY] == '.') {
            mensagem(4, 21, " ");
            mapa[fase][heroi.posx][heroi.posy] = '.';
            heroi.posx = proxX;
            heroi.posy = proxY;
            totalMovimentos++;
        }
        else if (mapa[fase][proxX][proxY] == 'M' || mapa[fase][proxX][proxY] == 'B') {
            vivo = briga(proxX, proxY);
            totalMovimentos++;

            if (vivo && mapa[fase][proxX][proxY] == '.') {
                mapa[fase][heroi.posx][heroi.posy] = '.';
                heroi.posx = proxX;
                heroi.posy = proxY;
            }
        }
        else if (mapa[fase][proxX][proxY] == 'E') {
            if (temChave) {
                mapa[fase][heroi.posx][heroi.posy] = '.';
                totalMovimentos++;
                mostrar_mapa();

                if (fase < QNTD_MAPAS - 1) {
                    gotoxy(4, 21); printf("Boa! Passou para a Fase %d!", fase + 2);
                    getch();
                    fase++;
                    temChave = 0;
                    heroi.posx = heroi.posy = 0;
                    inicializarMapa();
                    Spawn(monstrosPorFase[fase]);
                    system("cls");
                } else {
                    gotoxy(4, 21); printf("%s, Parab\xC3\xA9ns bro zerou o jogo!", nomeJogador);
                    salvarResultado("VIT\xC3\x93RIA", nomeJogador);
                    getch();
                    vivo = 0;
                }
            } else {
                mensagem(4, 21, "Trancado! Pegue a chave com o Boss primeiro.");
            }
        }

        if (vivo && (heroi.posx == proxX && heroi.posy == proxY)) {
            for (m = 0; m < monstrosPorFase[fase]; m++) {
                if (monstros[m].ativo) {
                    int proxXM = monstros[m].posx;
                    int proxYM = monstros[m].posy;

                    int diffX = heroi.posx - monstros[m].posx;
                    int diffY = heroi.posy - monstros[m].posy;

                    if (abs(diffX) >= abs(diffY)) {
                        if (diffX > 0) proxXM++;
                        else if (diffX < 0) proxXM--;
                    } else {
                        if (diffY > 0) proxYM++;
                        else if (diffY < 0) proxYM--;
                    }

                    if (proxXM >= 0 && proxXM < TAM && proxYM >= 0 && proxYM < TAM) {
                        if (mapa[fase][proxXM][proxYM] == '.') {
                            mapa[fase][monstros[m].posx][monstros[m].posy] = '.';
                            monstros[m].posx = proxXM;
                            monstros[m].posy = proxYM;
                            mapa[fase][proxXM][proxYM] = 'M';
                        }
                    }
                }
            }
        }
    }

    if (vivo && mapa[fase][heroi.posx][heroi.posy] != 'E') {
        mapa[fase][heroi.posx][heroi.posy] = 'H';
    }
    return vivo;
}

void loopDoJogo() {
char letra;
int vivo = 1;

system("cls");
moldura(8, 14, 20, 60, 0);
gotoxy(22, 11); printf("Nome do Her\xC3\xB3i (Max 10): ");

int i = 0;
int ch;
while (1) {
ch = getch();

if (ch == 0 || ch == 224) {
getch();
continue;
}

if (ch == 13 && i > 0) {
nomeJogador[i] = '\0';
break;
}
else if (ch == 8) {
if (i > 0) {
i--;
printf("\b \b");
}
}
else if (((ch >= 32 && ch <= 126) || (ch >= 128 && ch <= 254)) && i < 10) {
nomeJogador[i] = (char)ch;
i++;
printf("%c", ch);
}
}

inicializarMapa();
temChave = 0;
totalMovimentos = 0;
monstrosDerrotados = 0;
fase = 0;
heroi.posx = heroi.posy = 0;

bonusDano = 0;
armadura = 0;
vidaMaxima = 40;
heroi.vida = vidaMaxima;

mapa[fase][heroi.posx][heroi.posy] = 'H';

system("cls");
Spawn(monstrosPorFase[fase]);

do {
mostrar_mapa();
int monstrosPerto = contarMonstrosAoRedor(heroi.posx, heroi.posy);

gotoxy(26, 22);
if (monstrosPerto > 0) printf("[!] Alerta: %d monstros por perto! ", monstrosPerto);
else printf("[~] Arredores seguros... ");

letra = getch();
vivo = movi(letra);
} while (letra != 27 && vivo == 1);

if (heroi.vida <= 0) {
salvarResultado("DERROTA", nomeJogador);
getch();
}
}

int main() {
SetConsoleOutputCP(65001);
SetConsoleCP(65001);

char opcao;
srand((unsigned int)time(NULL));

do {
system("cls");
moldura(5, 15, 22, 58, 0);

gotoxy(32, 7); printf("Legado das Ru\xC3\xADnas");

gotoxy(26, 9); printf("1. Iniciar Novo Jogo");
gotoxy(26, 11); printf("2. Ver Hist\xC3\xB3rico");
gotoxy(26, 13); printf("3. Sair do Jogo");

gotoxy(6, 17); printf("Desenvolvido por aluno do 1\xC2\xBA semestre Ci\xC3\xAAncia da Computa\xC3\xA7\xC3\xA3o UTFPR-MD");
gotoxy(9, 19); printf("Aluno: Leonardo Mantovani");

opcao = getch();
if (opcao == '1') loopDoJogo();
else if (opcao == '2') exibirHistorico();

} while (opcao != '3' && opcao != 27);

system("cls");
printf("Obrigado por jogar Legado das Ru\xC3\xADnas!\n");
return 0;
}
