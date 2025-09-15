// #ifdef __APPLE__
//     #define GL_SILENCE_DEPRECATION
//     #include <GLUT/glut.h>
//     #include <OpenGL/gl.h>
//     #include <OpenGL/glu.h>
// #else
//     #include <GL/freeglut.h>
//     #include <GL/gl.h>
//     #include <GL/glu.h>
// #endif

// #include <iostream>
// #include <stdio.h>
// #include <cstdlib>
// #include <ctime>
// #include <vector>
// #include <cmath>
// #include "Object.cpp"
// #include "LinkedList.cpp"
// #include "glut_text.h"

// struct Montanha {
//     std::vector<float> coordenadas_x;
//     std::vector<float> coordenadas_y;
// };

// Montanha montanha;

// float xPlayer = -3.5;
// float yPlayer = 0;
// float zPlayer = 0;
 
// float xEP = xPlayer;
// float xDP = xPlayer + 0.4;

// double gravity = 0.0015f;
// double jumpStrength = 0.04f;
// double newJumpStrength = jumpStrength;
// double decremento = -0.02f;

// int score = 0;
// int scoreScreen = 0;
// int scoreLavender = 20;
// int highscore = 0;


// int chaosSeed = 0;
// int chaosDuration = 0;
// int stopChaos = 0;

// int crono = 0;

// bool gameOver = false;
// bool chaosMode = false;
// bool change = false;
// bool newHS = false;

// bool lavenderHaze = false;

// //
// // Armazenando os modos de iluminacao
// float globalAmb0[] = {0.5f, 0.5f, 0.5f, 1.f};
    
// float light0[4][4] = {
// {0.1f, 0.1f, 0.1f, 1.f}, // ambiente
// {0.8f, 0.8f, 0.8f, 1.f}, // diffuse
// {1.f, 1.f, 1.f, 1.f}, // specular
// {3.0f, 1.5f, 2.0f, 1.f} // position
// };
	
// float globalAmb1[] = {0.05f, 0.05f, 0.05f, 0.5f};
// float light1[4][4] = {
// {0.05f, 0.05f, 0.05f, 0.5f}, // ambiente
// {0.8f, 0.8f, 0.8f, 1.f}, // diffuse
// {1.f, 1.f, 1.f, 1.f}, // specular
// {12.0f, 1.0f, 0.0f, 1.f} // position
// };
// //
// //

// float gap = 1.2;
// float reshape_ratio = 1.0; // Manter proporcional a projecao


// void init(void);
// void keyboard (unsigned char key, int x, int y);
// void display(void);
// void reshape (int w, int h);
// void update(int value);
// float randomNumber(float min, float max);
// Montanha generate();
// void resetGame();

// Player player = Player(xPlayer, yPlayer, zPlayer, false);
// LinkedList<Pipe> pipeList;

// int main(int argc, char** argv) {
//     // Inicializa a semente para a fun��o rand() usando o tempo atual
//     std::srand(static_cast<unsigned int>(std::time(NULL)));	
//     chaosSeed = randomNumber(8, 16);
//     montanha = generate();
	
//     glutInit(&argc, argv);
//     glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
//     glEnable(GL_DEPTH_TEST);
//     glutInitWindowSize(1200, 675);
//     glutInitWindowPosition(0, 0);
//     glutCreateWindow("Flappy Bird 3D");
    
//     pipeList.enqueue(Pipe(0, randomNumber(-2.0, 2.0), 0, gap));
//     pipeList.enqueue(Pipe(4, randomNumber(-2.0, 2.0), 0, gap));
//     pipeList.enqueue(Pipe(8, randomNumber(-2.0, 2.0), 0, gap));

// 	// Fun��es de Callback
//     glutDisplayFunc(display);
//     glutKeyboardFunc(keyboard);
//     glutReshapeFunc(reshape);
//     glutTimerFunc(25, update, 0);

//     init();
//     glutMainLoop();
//     return 0;
// }

// void init(void){
//     glClearColor(0.19f, 0.75f, 0.87f, 1.0);
    
//     glEnable(GL_DEPTH_TEST);
    
//     glEnable(GL_LIGHTING);
//     glEnable(GL_LIGHT0);
    
//     glEnable(GL_COLOR_MATERIAL);
    
//     glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb0);
    
//     glLightfv(GL_LIGHT0, GL_AMBIENT, &light0[0][0]);
//     glLightfv(GL_LIGHT0, GL_DIFFUSE, &light0[1][0]);
//     glLightfv(GL_LIGHT0, GL_SPECULAR, &light0[2][0]);
//     glLightfv(GL_LIGHT0, GL_POSITION, &light0[3][0]);
    
// }

// void reshape (int w, int h){
//     glViewport (0, 0, (GLsizei) w, (GLsizei) h);
	
// 	// Define a matriz de proje��o
//     glMatrixMode(GL_PROJECTION);
//     glLoadIdentity();
//     //gluPerspective(45.0f, (float)w / (float)h, 1.0f, 100.0f);
//     gluPerspective(30, (float)w/(float)h , 5.0, 50.0); //(angulo, aspecto, ponto_proximo, ponto distante)
//     gluLookAt(0.0,1.0,9.0,  // posicao da camera (olho)
//               0.0,0.0,0.0,  // direcao da camera (geralmente para centro da cena)
//               0.0,1.0,0.0); // sentido ou orientacao da camera (de cabeca para cima)

//     // Define a matriz de modelo e visualiza��o
//     glMatrixMode(GL_MODELVIEW);
//     glLoadIdentity();
// }

// void keyboard (unsigned char key, int x, int y){
// 	switch (key) {
//         case 32: // Espa�o
//             player.setIsJumping(true);
//             jumpStrength = newJumpStrength;
//             break;
//         case 27: // Esc
//             exit(0);
//             break;
//         case 'm': // m
//         case 'M':
//         	if(scoreLavender >= 30){
//         		scoreScreen -= 10;
//         		crono = 3;
//         		scoreLavender = 0;
//         		lavenderHaze = true;
//         		if (newHS) highscore -= 10;
// 			}
// 			break;
// 		case 'r': // r - tecla para reiniciar o jogo
//         case 'R':
//             resetGame(); // Reinicia o jogo
//             break;
//     }
// }

// void drawBackground(bool chaosMode){
    
// 	if(!chaosMode && !lavenderHaze){
// 		glPushMatrix();
// 			glTranslatef(0.0, -4.1f, -4.0);
// 			glScalef(1.1, 1.1, 1.1);
// 			glColor3f(0.28f, 0.22f, 0.16f);
		
// 		    glBegin(GL_POLYGON);
// 		    for (size_t i = 0; i < montanha.coordenadas_x.size(); ++i) {
// 		        glVertex2f(montanha.coordenadas_x[i], montanha.coordenadas_y[i]); // Desenha os v�rtices da montanha
// 		    }
// 		    glEnd();
// 		glPopMatrix();
		
// 		// nuvem direita cima
// 		glPushMatrix();
// 		glColor3f(0.94f, 0.94f, 1.0f);
// 		glTranslatef(1.4, 0.5, -3.0);
// 		glPushMatrix();
// 			glTranslatef(0.4, 0.0, 0.0);
// 			glutSolidSphere(0.5, 40, 40);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(1.0, 0.0, 0.0);
// 			glutSolidSphere(0.45, 40, 40);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(0.1, -0.02, 0.3);
// 			glutSolidSphere(0.3, 40, 40);
// 		glPopMatrix();
// 		glPopMatrix();
		
// 		// nuvem esquerda
// 		glPushMatrix();
// 		glTranslatef(-4.0, -1.2, -3.0);
// 		glPushMatrix();
// 			glTranslatef(0.4, 0.0, 0.0);
// 			glutSolidSphere(0.7, 40, 40);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(1.2, 0.0, -0.2);
// 			glutSolidSphere(0.4, 40, 40);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(-0.1, -0.01, 0.34);
// 			glutSolidSphere(0.41, 40, 40);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(0.3, 0.4, 0.3);
// 			glutSolidSphere(0.3, 40, 40);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(0.8, -0.1, 0.2);
// 			glutSolidSphere(0.4, 40, 40);
// 		glPopMatrix();
// 		glPopMatrix();
// 		//return;
// 	}
// 	if (chaosMode){
// 		glColor3f(0.02f, 0.14f, 0.02f);
// 		glBegin(GL_QUADS);
// 			glVertex3f(-7.0f, 7.0f, -3.0f);
// 			glVertex3f(7.0f, 7.0f, -3.0f);
// 			glVertex3f(7.0f, -7.0f, -3.0f);
// 			glVertex3f(-7.0f, -7.0f, -3.0f);
// 		glEnd();
// 	}
// 	if(lavenderHaze){
// 		// nuvem direita cima
// 		glPushMatrix();
// 		glColor3f(0.8f, 0.5f, 0.8f);
// 		glTranslatef(1.4, 0.5, -3.0);
// 		glPushMatrix();
// 			glTranslatef(0.4, 0.0, 0.0);
// 			glutSolidSphere(0.5, 20, 20);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(1.0, 0.0, 0.0);
// 			glutSolidSphere(0.45, 20, 20);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(0.1, -0.02, 0.3);
// 			glutSolidSphere(0.3, 20, 20);
// 		glPopMatrix();
// 		glPopMatrix();
		
// 		// nuvem esquerda
// 		glPushMatrix();
// 		glColor3f(0.8f, 0.5f, 0.8f);
// 		glTranslatef(-4.0, -1.2, -3.0);
// 		glPushMatrix();
// 			glTranslatef(0.4, 0.0, 0.0);
// 			glutSolidSphere(0.7, 20, 20);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(1.2, 0.0, -0.2);
// 			glutSolidSphere(0.4, 20, 20);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(-0.4, -0.02, 0.3);
// 			glutSolidSphere(0.35, 20, 20);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(-0.1, -0.01, 0.34);
// 			glutSolidSphere(0.41, 20, 20);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(0.3, 0.4, 0.3);
// 			glutSolidSphere(0.3, 20, 20);
// 		glPopMatrix();
// 		glPushMatrix();
// 			glTranslatef(0.8, -0.1, 0.2);
// 			glutSolidSphere(0.4, 20, 20);
// 		glPopMatrix();
// 		glPopMatrix();
		
// 		// nuvem direita baixo
// 		// glPushMatrix();
// 		// glColor3f(0.8f, 0.5f, 0.8f);
// 		// glTranslatef(4.0, -2.0, -3.0);
// 		// glPushMatrix();
// 		// 	glTranslatef(0.4, 0.0, 0.0);
// 		// 	glutSolidSphere(0.7, 40, 40);
// 		// glPopMatrix();
// 		// glPushMatrix();
// 		// 	glTranslatef(1.2, 0.0, -0.2);
// 		// 	glutSolidSphere(0.4, 40, 40);
// 		// glPopMatrix();
// 		// glPushMatrix();
// 		// 	glTranslatef(-0.4, -0.02, 0.3);
// 		// 	glutSolidSphere(0.35, 40, 40);
// 		// glPopMatrix();
// 		// glPushMatrix();
// 		// 	glTranslatef(-0.1, -0.01, 0.34);
// 		// 	glutSolidSphere(0.41, 40, 40);
// 		// glPopMatrix();
// 		// glPushMatrix();
// 		// 	glTranslatef(0.3, 0.4, 0.3);
// 		// 	glutSolidSphere(0.3, 40, 40);
// 		// glPopMatrix();
// 		// glPushMatrix();
// 		// 	glTranslatef(0.8, -0.1, 0.2);
// 		// 	glutSolidSphere(0.4, 40, 40);
// 		// glPopMatrix();
// 		// glPopMatrix();
// 	}
// 	//ICONE AVISANDO SOBRE LAVENDER HAZE MODE
// 	if(scoreLavender >= 30){
// 		glPushMatrix();
// 			glColor3f(0.8f, 0.5f, 0.8f);
// 			glTranslatef(-2.8, -1.2, 3.0);
// 	    	glutWireSphere(0.1, 10, 10);
//     	glPopMatrix();
// 	}
// }

// void changeLighting(bool chaosMode){
// 	if (chaosMode){
// 	    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb1);
	    
// 	    glLightfv(GL_LIGHT0, GL_AMBIENT, &light1[0][0]);
// 	    glLightfv(GL_LIGHT0, GL_DIFFUSE, &light1[1][0]);
// 	    glLightfv(GL_LIGHT0, GL_SPECULAR, &light1[2][0]);
// 	    glLightfv(GL_LIGHT0, GL_POSITION, &light1[3][0]);
// 		change = !change;
// 		return;
// 	}

//     glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb0);
    
//     glLightfv(GL_LIGHT0, GL_AMBIENT, &light0[0][0]);
//     glLightfv(GL_LIGHT0, GL_DIFFUSE, &light0[1][0]);
//     glLightfv(GL_LIGHT0, GL_SPECULAR, &light0[2][0]);
//     glLightfv(GL_LIGHT0, GL_POSITION, &light0[3][0]);
//     change = !change;
//     return;
// }

// void display(void){
// 	// Apaga o video e o depth buffer, e reinicia a matriz
	
// 	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
//     glMatrixMode(GL_MODELVIEW);
//     glLoadIdentity();

//     // Desenha o jogador e os obst�culos
//     if(change){
// 		changeLighting(chaosMode);
// 	}
	
//     drawBackground(chaosMode);
//     player.drawPlayer(lavenderHaze);
// 	pipeList.drawList(decremento, lavenderHaze );
	
	
// 	glPushMatrix();
// 		// Desenhando textos na janela GLUT
// 	    glDisable(GL_LIGHTING); // Desliga a Luz para desenhar o texto
// 	    glColor3f(1.0f, 1.0f, 0.0f);
// 	     // seleciona a cor para o texto
// 	    float x = -reshape_ratio-0.45;
// 	    glTranslatef(0.0, 0.0, 3.0);
// 	    draw_text_stroke(x-0.5, 1.25, "HIGHSCORE: " + to_string(highscore));
// 	    if(chaosMode){
// 	    	glColor3f(0.02, 0.09, 1.0);
// 			glTranslatef(0.0, 0.2, 0.0);
// 	    	draw_text_stroke(x-0.5, 1.25, "!~~~~ MIDNIGHT ~~~~!");
// 		}
// 		if(lavenderHaze){
// 	    	glColor3f(0.8f, 0.5f, 0.8f);
// 			glTranslatef(0.0, 0.2, 0.0);
// 	    	draw_text_stroke(x-0.5, 1.25, "!~~~~ LAVENDER HAZE  ~~~~!");
// 		}
  		
//   		if(chaosMode) glColor3f(1.0, 1.0, 1.0);
// 	    if(!chaosMode) glColor3f(0.0, 0.0, 0.0);
// 		glTranslatef(0.0, -0.1, 0.0);
// 		draw_text_stroke(x-0.5, 1.25, "SCORE: " + to_string(scoreScreen));
//     glPopMatrix();
    
//     glEnable(GL_LIGHTING);

//     glutSwapBuffers();
// }

// void update(int value) {
//     // Atualiza a posi��o do jogador
//     if (player.getIsJumping()) {
//         player.setYCoord(player.getYCoord() + jumpStrength);
//         jumpStrength -= gravity;
        
//         if (player.getYCoord() < -4.5f || player.getYCoord() > 4.5f){
// 			gameOver = true;
// 			resetGame();
// 		}
        
//         LinkedList<Pipe>::Iterator it = pipeList.begin();
// 	    LinkedList<Pipe>::Iterator end = pipeList.end();
// 	    for (; it != end; ++it) {
// 	        Pipe& pipe = *it; 
// 	        // Fa�a algo com o item, por exemplo, desenhe
// 	        pipe.setXCoord(pipe.getXCoord()+decremento);
// 	        if (pipe.getXCoord() < -5.5f){
// 				pipeList.dequeue(pipe);
// 				pipeList.enqueue(Pipe(6.5, randomNumber(-2.0, 2.0), 0, gap));
// 				score++;
// 				scoreScreen++;
// 				scoreLavender++;
// 				if (highscore < scoreScreen){
// 					highscore = scoreScreen;
// 					newHS = true;
// 				}
				
// 				if (crono > 0){
// 					crono-=1;
// 					if (crono == 0) lavenderHaze = false;
// 				}
				
// 				if(score > 0 && score%4  == 0){
// 					newJumpStrength += newJumpStrength*0.02;
// 					gravity += gravity*0.02;
// 					decremento += decremento*0.05;
					
// 				}
// 				// chama o chaosMode
// 				if(score%chaosSeed == 0 && score >= (stopChaos + 2.5*chaosDuration)){
// 					chaosMode = true;
// 					change = true;
// 					chaosDuration = randomNumber(5, 11);
// 					stopChaos = score + chaosDuration;
// 				}
// 				if(score > stopChaos && chaosMode){
// 					chaosMode = false;
// 					change = true;
// 					chaosSeed = randomNumber(8, 15);
// 				}
				
				
// 			}
// 			if (xEP <= (pipe.getXCoord()+1.0) && xDP >= pipe.getXCoord() && !lavenderHaze){
// 				if (((player.getYCoord()) <= pipe.getYCoord()-(gap/2)) || (player.getYCoord()) >= pipe.getYCoord()+ (gap/2)){
// 					gameOver = true;
// 					resetGame();
// 				}
// 			}
// 	    }
//     }

//     // Atualiza a tela
//     glutPostRedisplay();
//     glutTimerFunc(10, update, 0);
// }

// float randomNumber(float min, float max) {
//     // Gera um n�mero inteiro aleat�rio no intervalo [min, max]
//     int range = static_cast<int>((max - min) * 1000.0f) + 1;
//     int numeroInteiro = std::rand() % range + static_cast<int>(min * 1000.0f);

//     // Converte o n�mero inteiro para um n�mero de ponto flutuante no intervalo [min, max]
//     float numeroFloat = static_cast<float>(numeroInteiro) / 1000.0f;

//     return numeroFloat;
// }

// Montanha generate() {
//     Montanha montanha;
//     const int numPontos = 30; // N�mero de pontos para a montanha
//     const float larguraMontanha = 14.0f; // Largura da montanha
//     const float alturaMontanha = 4.0f; // Altura da montanha

//     for (int i = 0; i < numPontos; ++i) {
//         float t = static_cast<float>(i) / (numPontos - 1); // Par�metro param�trico variando de 0 a 1
//         float x = -7.0f + t * larguraMontanha; // Varia��o ao longo do eixo x
//         float y = alturaMontanha * sin(3.14f * t); // Altura da montanha calculada com uma fun��o senoidal

//         montanha.coordenadas_x.push_back(x); // Adiciona a coordenada x � montanha
//         montanha.coordenadas_y.push_back(y); // Adiciona a coordenada y � montanha
//     }

//     return montanha;
// }

// void resetGame() {
//     // Redefinir todas as vari�veis do jogo para seus valores iniciais
//     gameOver = false;
//     change = chaosMode;
//     chaosMode = false;
//     lavenderHaze = false;
//     player.setIsJumping(false);
//     newHS = false;
//     score = 0;
//     scoreScreen = 0;
//     scoreLavender = 20;
//     jumpStrength = 0.04f;
//     newJumpStrength = jumpStrength;
//     gravity = 0.0015f;
//     decremento = -0.02f;
//     crono = 0;
//     stopChaos = 0;
//     chaosDuration = 0;
//     chaosSeed = randomNumber(8, 16);
//     xPlayer = -3.5;
//     yPlayer = 0;
//     zPlayer = 0;
//     player.setXCoord(xPlayer);
//     player.setYCoord(yPlayer);
//     player.setZCoord(zPlayer);
//     xEP = xPlayer;
//     xDP = xPlayer + 0.4;
//     pipeList.clear(); // Limpa a lista de tubos
//     pipeList.enqueue(Pipe(0, randomNumber(-2.0, 2.0), 0, gap));
//     pipeList.enqueue(Pipe(4, randomNumber(-2.0, 2.0), 0, gap));
//     pipeList.enqueue(Pipe(8, randomNumber(-2.0, 2.0), 0, gap));
// }

#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
    #include <GLUT/glut.h>
    #include <OpenGL/gl.h>
    #include <OpenGL/glu.h>
#else
    #include <GL/freeglut.h>
    #include <GL/gl.h>
    #include <GL/glu.h>
#endif

#include <iostream>
#include <stdio.h>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <cmath>
#include "Object.cpp"
#include "LinkedList.cpp"
#include "glut_text.h"

struct Montanha {
    std::vector<float> coordenadas_x;
    std::vector<float> coordenadas_y;
};

Montanha montanha;

float xPlayer = -3.5;
float yPlayer = 0;
float zPlayer = 0;

float xEP = xPlayer;
float xDP = xPlayer + 0.4;

double gravity = 0.0015f;
double jumpStrength = 0.04f;
double newJumpStrength = jumpStrength;
double decremento = -0.02f;

int score = 0;
int scoreScreen = 0;
int scoreLavender = 20;
int highscore = 0;

int chaosSeed = 0;
int chaosDuration = 0;
int stopChaos = 0;

int crono = 0;

bool gameOver = false;
bool chaosMode = false;
bool change = false;
bool newHS = false;
bool showGameOverScreen = false;

bool lavenderHaze = false;

int backgroundMode = 0; // 0 = mountain, 1 = forest, 2 = city

// lighting
float globalAmb0[] = {0.5f, 0.5f, 0.5f, 1.f};
float light0[4][4] = {
{0.1f, 0.1f, 0.1f, 1.f},
{0.8f, 0.8f, 0.8f, 1.f},
{1.f, 1.f, 1.f, 1.f},
{3.0f, 1.5f, 2.0f, 1.f}
};

float globalAmb1[] = {0.05f, 0.05f, 0.05f, 0.5f};
float light1[4][4] = {
{0.05f, 0.05f, 0.05f, 0.5f},
{0.8f, 0.8f, 0.8f, 1.f},
{1.f, 1.f, 1.f, 1.f},
{12.0f, 1.0f, 0.0f, 1.f}
};

float gap = 1.2;
float reshape_ratio = 1.0;

void init(void);
void keyboard (unsigned char key, int x, int y);
void display(void);
void reshape (int w, int h);
void update(int value);
float randomNumber(float min, float max);
Montanha generate();
void resetGame();
void drawBackground(bool chaosMode);
void changeLighting(bool chaosMode);

Player player = Player(xPlayer, yPlayer, zPlayer, false);
LinkedList<Pipe> pipeList;

int main(int argc, char** argv) {
    std::srand(static_cast<unsigned int>(std::time(NULL)));
    chaosSeed = randomNumber(8, 16);
    montanha = generate();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glEnable(GL_DEPTH_TEST);
    glutInitWindowSize(1200, 675);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Flappy Bird 3D");

    pipeList.enqueue(Pipe(0, randomNumber(-2.0, 2.0), 0, gap));
    pipeList.enqueue(Pipe(4, randomNumber(-2.0, 2.0), 0, gap));
    pipeList.enqueue(Pipe(8, randomNumber(-2.0, 2.0), 0, gap));

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);
    glutTimerFunc(25, update, 0);

    init();
    glutMainLoop();
    return 0;
}

void init(void){
    glClearColor(0.19f, 0.75f, 0.87f, 1.0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, &light0[0][0]);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, &light0[1][0]);
    glLightfv(GL_LIGHT0, GL_SPECULAR, &light0[2][0]);
    glLightfv(GL_LIGHT0, GL_POSITION, &light0[3][0]);
}

void reshape (int w, int h){
    glViewport (0, 0, (GLsizei) w, (GLsizei) h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(30, (float)w/(float)h , 5.0, 50.0);
    gluLookAt(0.0,1.0,9.0, 0.0,0.0,0.0, 0.0,1.0,0.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void drawBackground(bool chaosMode){
    if(chaosMode){
        glColor3f(0.02f, 0.14f, 0.02f);
        glBegin(GL_QUADS);
            glVertex3f(-7.0f, 7.0f, -3.0f);
            glVertex3f(7.0f, 7.0f, -3.0f);
            glVertex3f(7.0f, -7.0f, -3.0f);
            glVertex3f(-7.0f, -7.0f, -3.0f);
        glEnd();
        return;
    }

    if(lavenderHaze){
        return;
    }

    // Normal backgrounds
    if(backgroundMode == 0){
    // Mountains
    glPushMatrix();
        glTranslatef(0.0, -4.1f, -4.0);
        glScalef(1.1, 1.1, 1.1);
        glColor3f(0.28f, 0.22f, 0.16f);
        glBegin(GL_POLYGON);
        for (size_t i = 0; i < montanha.coordenadas_x.size(); ++i) {
            glVertex2f(montanha.coordenadas_x[i], montanha.coordenadas_y[i]);
        }
        glEnd();
    glPopMatrix();

    // ☁️ Clouds always with mountain background
    glPushMatrix();
        glColor3f(0.9f, 0.9f, 0.9f); // light grey/white
        glTranslatef(1.4, 0.5, -3.0);
        glutSolidSphere(0.5, 20, 20);
        glTranslatef(0.6, 0.0, 0.0);
        glutSolidSphere(0.45, 20, 20);
        glTranslatef(-1.2, -0.2, 0.3);
        glutSolidSphere(0.4, 20, 20);
    glPopMatrix();

    glPushMatrix();
        glColor3f(0.9f, 0.9f, 0.9f);
        glTranslatef(-4.0, -1.2, -3.0);
        glutSolidSphere(0.7, 20, 20);
        glTranslatef(0.8, 0.0, -0.2);
        glutSolidSphere(0.5, 20, 20);
        glTranslatef(0.6, 0.0, 0.2);
        glutSolidSphere(0.4, 20, 20);
    glPopMatrix();
}

    else if(backgroundMode == 1){
        // Forest
        glPushMatrix();
        for(int i=-6; i<=6; i+=2){
            glPushMatrix();
                glTranslatef(i, -2.5, -4.0);
                glColor3f(0.4f, 0.26f, 0.13f);
                glutSolidCube(0.2);
                glTranslatef(0.0, 0.5, 0.0);
                glColor3f(0.0f, 0.5f, 0.0f);
                glutSolidSphere(0.5, 20, 20);
            glPopMatrix();
        }
        glPopMatrix();
    }
    else if(backgroundMode == 2){
        // City buildings
        glPushMatrix();
        for(int i=-6; i<=6; i+=2){
            glPushMatrix();
                glTranslatef(i, -2.5, -4.5);
                float height = (rand() % 3 + 1);
                glScalef(1.0, height, 1.0);
                glColor3f(0.2f, 0.2f, 0.2f);
                glutSolidCube(1.0);
            glPopMatrix();
        }
        glPopMatrix();
    }

    if(scoreLavender >= 30){
        glPushMatrix();
            glColor3f(0.8f, 0.5f, 0.8f);
            glTranslatef(-2.8, -1.2, 3.0);
            glutWireSphere(0.1, 10, 10);
        glPopMatrix();
    }
}

void changeLighting(bool chaosMode){
    if (chaosMode){
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb1);
        glLightfv(GL_LIGHT0, GL_AMBIENT, &light1[0][0]);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, &light1[1][0]);
        glLightfv(GL_LIGHT0, GL_SPECULAR, &light1[2][0]);
        glLightfv(GL_LIGHT0, GL_POSITION, &light1[3][0]);
        change = !change;
        return;
    }
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, &light0[0][0]);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, &light0[1][0]);
    glLightfv(GL_LIGHT0, GL_SPECULAR, &light0[2][0]);
    glLightfv(GL_LIGHT0, GL_POSITION, &light0[3][0]);
    change = !change;
    return;
}

void renderBitmapString(float x, float y, void *font, const std::string &str) {
    glRasterPos2f(x, y);
    for (char c : str) {
        glutBitmapCharacter(font, c);
    }
}


// inside display()
void display(void){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // glMatrixMode(GL_MODELVIEW);
    // glLoadIdentity();

		// 🔹 Switch to 2D mode for HUD
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, 800, 0, 600);   // screen size (adjust if needed)
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	// 🔹 Draw Score + High Score (top-left)
	glColor3f(0.0f, 0.0f, 1.0f);   // RGB = (0, 0, 255)
	renderBitmapString(10, 570, GLUT_BITMAP_HELVETICA_18, "Score: " + std::to_string(scoreScreen));
	renderBitmapString(10, 545, GLUT_BITMAP_HELVETICA_18, "High: " + std::to_string(highscore));

	// 🔹 Restore back to 3D
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);

    if(change){
        changeLighting(chaosMode);
    }

    drawBackground(chaosMode);
    player.drawPlayer(lavenderHaze);
    pipeList.drawList(decremento, lavenderHaze);

	// 🔹 Show scores (top-left corner)
	glColor3f(1.0f, 1.0f, 1.0f);
	glRasterPos2f(-6.0f, 3.5f);
	std::string scoreText = "Score: " + std::to_string(scoreScreen);
	for (char c : scoreText) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

	glRasterPos2f(-6.0f, 3.2f);
	std::string highText = "High: " + std::to_string(highscore);
	for (char c : highText) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);


    // 🔹 If Game Over, draw overlay
    if(showGameOverScreen){
        glColor3f(1.0f, 0.0f, 0.0f);
        glRasterPos2f(-1.2f, 1.0f);
        std::string over = "GAME OVER";
        for(char c : over) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

        glColor3f(1.0f, 1.0f, 1.0f);
        glRasterPos2f(-1.2f, 0.5f);
        std::string finalScore = "Current Score: " + std::to_string(scoreScreen);
        for(char c : finalScore) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

        glRasterPos2f(-1.2f, 0.0f);
        std::string bestScore = "High Score: " + std::to_string(highscore);
        for(char c : bestScore) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);

        glColor3f(0.7f, 0.7f, 1.0f);
        glRasterPos2f(-1.8f, -0.5f);
        std::string restartMsg = "Press SPACE to Restart";
        for(char c : restartMsg) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }

    glutSwapBuffers();
}


// inside update()
void update(int value) {
    if (gameOver) {
        glutPostRedisplay();
        glutTimerFunc(10, update, 0);
        return; // 🔹 Pause everything when game is over
    }

    if (player.getIsJumping()) {
        player.setYCoord(player.getYCoord() + jumpStrength);
        jumpStrength -= gravity;

        if (player.getYCoord() < -4.5f || player.getYCoord() > 4.5f){
            gameOver = true;
            showGameOverScreen = true;  // 🔹 show overlay
        }

        LinkedList<Pipe>::Iterator it = pipeList.begin();
        LinkedList<Pipe>::Iterator end = pipeList.end();
        for (; it != end; ++it) {
            Pipe& pipe = *it;
            pipe.setXCoord(pipe.getXCoord()+decremento);
            if (pipe.getXCoord() < -5.5f){
                pipeList.dequeue(pipe);
                pipeList.enqueue(Pipe(6.5, randomNumber(-2.0, 2.0), 0, gap));
                score++;
                scoreScreen++;
                scoreLavender++;

                if (highscore < scoreScreen){
                    highscore = scoreScreen;
                    newHS = true;
                }

                if(score % 10 == 0){
                    backgroundMode = (backgroundMode + 1) % 3;
                }
            }
            if (xEP <= (pipe.getXCoord()+1.0) && xDP >= pipe.getXCoord() && !lavenderHaze){
                if (((player.getYCoord()) <= pipe.getYCoord()-(gap/2)) || (player.getYCoord()) >= pipe.getYCoord()+ (gap/2)){
                    gameOver = true;
                    showGameOverScreen = true; // 🔹 show overlay
                }
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(10, update, 0);
}

float randomNumber(float min, float max) {
    int range = static_cast<int>((max - min) * 1000.0f) + 1;
    int numeroInteiro = std::rand() % range + static_cast<int>(min * 1000.0f);
    float numeroFloat = static_cast<float>(numeroInteiro) / 1000.0f;
    return numeroFloat;
}

Montanha generate() {
    Montanha montanha;
    const int numPontos = 30;
    const float larguraMontanha = 14.0f;
    const float alturaMontanha = 4.0f;

    for (int i = 0; i < numPontos; ++i) {
        float t = static_cast<float>(i) / (numPontos - 1);
        float x = -7.0f + t * larguraMontanha;
        float y = alturaMontanha * sin(3.14f * t);
        montanha.coordenadas_x.push_back(x);
        montanha.coordenadas_y.push_back(y);
    }
    return montanha;
}

// inside keyboard()
void keyboard(unsigned char key, int x, int y){
    switch (key) {
        case 32: // space
            if(showGameOverScreen){
                resetGame();          // 🔹 Restart clean
                showGameOverScreen = false;
            } else {
                player.setIsJumping(true);
                jumpStrength = newJumpStrength;
            }
            break;
        case 27:
            exit(0);
            break;
        case 'r':
        case 'R':
            resetGame();
            showGameOverScreen = false;
            break;
    }
}

// resetGame()
void resetGame() {
    gameOver = false;
    showGameOverScreen = false;   // 🔹 clear overlay
    change = chaosMode;
    chaosMode = false;
    lavenderHaze = false;
    player.setIsJumping(false);
    newHS = false;
    score = 0;
    scoreScreen = 0;
    scoreLavender = 20;
    jumpStrength = 0.04f;
    newJumpStrength = jumpStrength;
    gravity = 0.0015f;
    decremento = -0.02f;
    crono = 0;
    stopChaos = 0;
    chaosDuration = 0;
    chaosSeed = randomNumber(8, 16);
    backgroundMode = 0;
    xPlayer = -3.5;
    yPlayer = 0;
    zPlayer = 0;
    player.setXCoord(xPlayer);
    player.setYCoord(yPlayer);
    player.setZCoord(zPlayer);
    xEP = xPlayer;
    xDP = xPlayer + 0.4;
    pipeList.clear();
    pipeList.enqueue(Pipe(0, randomNumber(-2.0, 2.0), 0, gap));
    pipeList.enqueue(Pipe(4, randomNumber(-2.0, 2.0), 0, gap));
    pipeList.enqueue(Pipe(8, randomNumber(-2.0, 2.0), 0, gap));
}