/* 
Alunos: Geraldo Antonio Silva Neto
        Giovana Miechotek Sestal

Aviso: Este código requer além do freeglut, a instalação do FFmpeg
para reprodução de arquivos MP3 via linha de comando. utilize o comando abaixo para instalar:
sudo apt-get install ffmpeg
*/

#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>
#include <iostream>
#include <dirent.h>

float rot = 0.0f;
float pulso = 0.0f;
bool musicaTocando = false;

// Estrutura para luz dinâmica
struct LuzDinamica {
    float x, y, z;
    float r, g, b;
    float intensidade;
    float duracao;
};

std::vector<LuzDinamica> luzesColoridas;

// Função para listar arquivos MP3 da pasta audios
std::vector<std::string> obterArquivosAudio() {
    std::vector<std::string> arquivos;
    DIR* dir = opendir("audios");
    if (dir != nullptr) {
        struct dirent* entrada;
        while ((entrada = readdir(dir)) != nullptr) {
            std::string nome = entrada->d_name;
            if (nome.find(".mp3") != std::string::npos) {
                arquivos.push_back("audios/" + nome);
            }
        }
        closedir(dir);
    }
    return arquivos;
}

// Função para tocar áudio aleatório
void tocarAudioAleatorio() {
    static std::vector<std::string> arquivos = obterArquivosAudio();
    if (!arquivos.empty()) {
        int indice = rand() % arquivos.size();
        std::string comando = "ffplay -nodisp -autoexit \"" + arquivos[indice] + "\" > /dev/null 2>&1 &";
        system(comando.c_str());
        musicaTocando = true;
        std::cout << "Tocando: " << arquivos[indice] << std::endl;
    }

    // desligar a música após 10 segundos
    glutTimerFunc(10000, [](int){
        musicaTocando = false;
        system("pkill ffplay");
    }, 0);

}

// Função para criar luzes coloridas aleatórias
void criarLuzesColoridas() {
    luzesColoridas.clear();
    for (int i = 0; i < 6; i++) {
        LuzDinamica luz;
        luz.x = (rand() % 100 - 50) * 0.1f;
        luz.y = (rand() % 100) * 0.05f + 0.5f;
        luz.z = (rand() % 100 - 50) * 0.1f;
        luz.r = (rand() % 100) * 0.01f;
        luz.g = (rand() % 100) * 0.01f;
        luz.b = (rand() % 100) * 0.01f;
        luz.intensidade = 1.0f;
        luz.duracao = 2.0f;
        luzesColoridas.push_back(luz);
    }
}

// Desenha um disco
void disco(float raio, int fatias) {
    GLUquadric* quad = gluNewQuadric();
    gluDisk(quad, 0, raio, fatias, 1);
    gluDeleteQuadric(quad);
}

// Desenha o alto-falante (cone)
void altoFalante(float raio, float profundidade) {
    // Borda externa (anel)
    glColor3f(0.2, 0.2, 0.2);
    glPushMatrix();
        GLUquadric* quad = gluNewQuadric();
        gluDisk(quad, raio * 0.7, raio, 32, 1);
        gluDeleteQuadric(quad);
    glPopMatrix();
    
    // Cone do alto-falante
    glColor3f(0.15, 0.15, 0.15);
    glPushMatrix();
        glTranslatef(0, 0, -profundidade);
        glutSolidCone(raio * 0.6, profundidade, 32, 16);
    glPopMatrix();
    
    // Centro (cúpula)
    glColor3f(0.8, 0.8, 0.8);
    glPushMatrix();
        glTranslatef(0, 0, 0.05);
        glutSolidSphere(raio * 0.2, 16, 16);
    glPopMatrix();
}

// Desenha a caixa de som JBL
void caixaDeSom() {
    // Corpo principal (paralelepípedo arredondado)
    glColor3f(0.1, 0.1, 0.1);
    glPushMatrix();
        glScalef(1.0, 2.0, 0.8);
        glutSolidCube(1.0);
    glPopMatrix();
    
    // Grade frontal (malha)
    glColor3f(0.3, 0.3, 0.3);
    glPushMatrix();
        glTranslatef(0, 0, 0.41);
        glScalef(0.95, 1.95, 0.05);
        glutSolidCube(1.0);
    glPopMatrix();
    
    // Alto-falante superior (woofer grande)
    glPushMatrix();
        glTranslatef(0, 0.5, 0.44);
        float escalaWoofer = musicaTocando ? 1.0 + sin(pulso * 8.0) * 0.03 : 1.0;
        glScalef(escalaWoofer, escalaWoofer, 1.0);
        altoFalante(0.35, 0.1);
    glPopMatrix();
    
    // Alto-falante inferior (woofer grande)
    glPushMatrix();
        glTranslatef(0, -0.5, 0.44);
        float escalaWoofer2 = musicaTocando ? 1.0 + sin(pulso * 8.0 + 3.14) * 0.03 : 1.0;
        glScalef(escalaWoofer2, escalaWoofer2, 1.0);
        altoFalante(0.35, 0.1);
    glPopMatrix();
    
    // Tweeter (alto-falante pequeno no topo)
    glPushMatrix();
        glTranslatef(0, 0.95, 0.44);
        altoFalante(0.1, 0.05);
    glPopMatrix();
    
    // Logo JBL (simulado com um retângulo)
    glColor3f(1.0, 0.3, 0.0); // Laranja
    glPushMatrix();
        glTranslatef(0, -0.95, 0.44);
        glScalef(0.3, 0.08, 0.01);
        glutSolidCube(1.0);
    glPopMatrix();
    
    // Alça superior
    glColor3f(0.15, 0.15, 0.15);
    glPushMatrix();
        glTranslatef(0, 1.1, 0);
        glRotatef(90, 0, 1, 0);
        glutSolidTorus(0.05, 0.3, 16, 32);
    glPopMatrix();
    
    // Base (pés de borracha)
    glColor3f(0.05, 0.05, 0.05);
    for (int i = 0; i < 4; i++) {
        float angulo = i * 90.0;
        float x = cos(angulo * 3.14159 / 180.0) * 0.4;
        float z = sin(angulo * 3.14159 / 180.0) * 0.3;
        glPushMatrix();
            glTranslatef(x, -1.05, z);
            GLUquadric* quadPe = gluNewQuadric();
            gluCylinder(quadPe, 0.08, 0.08, 0.05, 16, 1);
            gluDeleteQuadric(quadPe);
        glPopMatrix();
    }
    
    // LED de status (se tocando)
    if (musicaTocando) {
        glColor3f(0.0, 1.0, 0.0); // Verde quando tocando
        float brilho = 0.5 + 0.5 * sin(pulso * 4.0);
        glColor3f(0.0, brilho, 0.0);
    } else {
        glColor3f(0.5, 0.0, 0.0); // Vermelho quando parado
    }
    glPushMatrix();
        glTranslatef(0.35, 0.95, 0.44);
        glutSolidSphere(0.03, 16, 16);
    glPopMatrix();
}

// Desenha o chão
void chao() {
    glDisable(GL_LIGHTING);
    glColor3f(0.3, 0.3, 0.35);
    glBegin(GL_QUADS);
        glVertex3f(-10, -1.1, -10);
        glVertex3f(10, -1.1, -10);
        glVertex3f(10, -1.1, 10);
        glVertex3f(-10, -1.1, 10);
    glEnd();
    glEnable(GL_LIGHTING);
}

// Função de display
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(3, 1.5, 4, 0, 0, 0, 0, 1, 0);

    // Atualizar e renderizar luzes dinâmicas
    for (size_t i = 0; i < luzesColoridas.size(); i++) {
        int indice = GL_LIGHT1 + i;
        if (indice <= GL_LIGHT7) {
            glEnable(indice);
            
            GLfloat cor[] = {
                luzesColoridas[i].r * luzesColoridas[i].intensidade,
                luzesColoridas[i].g * luzesColoridas[i].intensidade,
                luzesColoridas[i].b * luzesColoridas[i].intensidade,
                1.0f
            };
            GLfloat posicao[] = {
                luzesColoridas[i].x,
                luzesColoridas[i].y,
                luzesColoridas[i].z,
                1.0f
            };
            
            glLightfv(indice, GL_DIFFUSE, cor);
            glLightfv(indice, GL_SPECULAR, cor);
            glLightfv(indice, GL_POSITION, posicao);
        }
    }

    // Rotação da caixa
    glRotatef(rot, 0, 1, 0);

    chao();
    caixaDeSom();

    glutSwapBuffers();
    glutPostRedisplay();
    
    // Animações
    rot += 0.03f;
    if (musicaTocando) {
        pulso += 0.1f;
    }
    
    // Atualizar luzes dinâmicas
    for (size_t i = 0; i < luzesColoridas.size(); i++) {
        luzesColoridas[i].duracao -= 0.01f;
        luzesColoridas[i].intensidade = luzesColoridas[i].duracao / 2.0f;
    }
    
    // Remover luzes que expiraram
    for (int i = luzesColoridas.size() - 1; i >= 0; i--) {
        if (luzesColoridas[i].duracao <= 0) {
            int indice = GL_LIGHT1 + i;
            if (indice <= GL_LIGHT7) {
                glDisable(indice);
            }
            luzesColoridas.erase(luzesColoridas.begin() + i);
        }
    }

}

// Teclado
void teclado(unsigned char key, int, int) {
    if (key == 27) { // ESC
        
        if(musicaTocando) {
            system("pkill ffplay");
        }
        exit(0);
    }
    
    // Qualquer tecla ativa as luzes e toca áudio
    criarLuzesColoridas();
    tocarAudioAleatorio();
}

// Inicialização
void init() {
    srand(time(0));
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    // Luz ambiente
    GLfloat luzAmbiente[] = {0.3, 0.3, 0.3, 1.0};
    GLfloat luzDifusa[] = {0.8, 0.8, 0.8, 1.0};
    GLfloat posicaoLuz[] = {5.0, 5.0, 5.0, 1.0};

    glLightfv(GL_LIGHT0, GL_AMBIENT, luzAmbiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);
    glLightfv(GL_LIGHT0, GL_POSITION, posicaoLuz);

    glClearColor(0.1, 0.1, 0.15, 1.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 800.0 / 600.0, 0.1, 100.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Caixa de Som JBL");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(teclado);

    glutMainLoop();
    return 0;
}
