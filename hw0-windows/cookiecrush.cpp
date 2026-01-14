//============================================================================
// Name        : cookie-crush.cpp
// Author      : 
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Cookie  Crush...
//============================================================================
#ifndef COOKIE_CRUSH_CPP
#define COOKIE_CRUSH_CPP
//#include <GL/gl.h>
//#include <GL/glut.h>
#include <iostream>
#include<string>
#include<cmath>
#include<fstream>
#include<Windows.h>
#include<iomanip>
#include<mmsystem.h>
#include "util.h"
#include <GL/glut.h>
#pragma comment(lib, "winmm.lib")
using namespace std;
#define MAX(A,B) ((A) > (B) ? (A):(B)) // defining single line functions....
#define MIN(A,B) ((A) < (B) ? (A):(B))
#define ABS(A) ((A) < (0) ? -(A):(A))
#define FPS 10
#define KEY_ESC 27 // A
int xaxis, yaxis, xaxis2, yaxis2, counter = 0;
// 20,30,30 - radius in pixels
const int bradius = 30; // Cookie radius in pixels...
int moves = 10;
int high ;
string highest;
string highname;
int lastframe = 0;
int width = 930, height = 660; // i have set my window size to be 800 x 600
//int width = 1920, height = 1080; // i have set my window size to be 800 x 600
int dball = 0; // difference between cookies center of 0 pixels
int byoffset = bradius + dball; // 2 * bradius + dball; // board yoffset

int arr[10][15];//Intiliaze an arr of 10 rows and 15 columns

void delay(int milliseconds)
{
	glutTimerFunc(milliseconds, delay, milliseconds);
}

void draw_button()
{
	delay(1000);
}
float score = 0;
int setcolor, psetcolor;
string name;
string reading;
string copyname;
string newname;
enum GameState { // Use to check different states of game...
	Ready, Shot, Over, RemoveCluster
};
GameState gamestate = Ready;
void Timer(int m);
const int ncookies = 6;
enum Cookies
{
	CK_BISCUIT, CK_BURGER, CK_CROISSONT, CK_CUPCAKE, CK_DONUT, CK_STAR 
};
GLuint texture[ncookies];
GLuint tid[ncookies];
string tnames[] = { "biscuit.png", "burger.png", "croissont.png", "cupcake.png",
"donut.png", "star.png" };
GLuint mtid[ncookies];
int cwidth = 60, cheight = 60; // 60x60 pixels cookies width & height...
void RegisterTextures()
//Function is used to load the textures from the files and display //
// Please do not change	it...
{
	// allocate a texture name
	glGenTextures(ncookies, tid);

	vector<unsigned char> data;
	ifstream ifile("image-data.bin", ios::binary | ios::in);
	if (!ifile) {
		cout << " Couldn't Read the Image Data file ";
		exit(-1);
	}
	// now load each cookies data...
	int length;
	ifile.read((char*)&length, sizeof(int));
	data.resize(length, 0);
	for (int i = 0; i < ncookies; ++i) {

		// Read current cookie

		ifile.read((char*)&data[0], sizeof(char) * length);

		mtid[i] = tid[i];
		// select our current texture
		glBindTexture(GL_TEXTURE_2D, tid[i]);

		// select modulate to mix texture with color for shading
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

		// when texture area is small, bilinear filter the closest MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
			GL_LINEAR_MIPMAP_NEAREST);
		// when texture area is large, bilinear filter the first MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// if wrap is true, the texture wraps over at the edges (repeat)
		//       ... false, the texture ends at the edges (clamp)
		bool wrap = true;
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
			wrap ? GL_REPEAT : GL_CLAMP);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
			wrap ? GL_REPEAT : GL_CLAMP);

		// build our texture MIP maps
		gluBuild2DMipmaps(GL_TEXTURE_2D, 3, cwidth, cheight, GL_RGB,
			GL_UNSIGNED_BYTE, &data[0]);
	}
	ifile.close();
}
//void timerFunction(int value)
//{
//	// Code to execute after the delay
//
//	// Add the timer function call to introduce a continuous delay
//	glutTimerFunc(1000, timerFunction, 0);
//}
void DrawCookie(const Cookies& cname, int sx, int sy, int cwidth = 60,
	int cheight = 60)
	/*Draws a specfic cookie at given position coordinate
	* sx = position of x-axis from left-bottom
	* sy = position of y-axis from left-bottom
	* cwidth= width of displayed cookie in pixels
	* cheight= height of displayed cookiei pixels.
	* */
{
	float fwidth = (float)cwidth / width * 2, fheight = (float)cheight
		/ height * 2;
	float fx = (float)sx / width * 2 - 1, fy = (float)sy / height * 2 - 1;

	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, mtid[cname]);
	//	glTranslatef(0, 0, 0);
	//	glRotatef(-M_PI / 2, 0, 0, 1);
	glBegin(GL_QUADS);
	glTexCoord2d(0.0, 0.0);
	glVertex2d(fx, fy);
	glTexCoord2d(1.0, 0.0);
	glVertex2d(fx + fwidth, fy);
	glTexCoord2d(1.0, 1.0);
	glVertex2d(fx + fwidth, fy + fheight);
	glTexCoord2d(0.0, 1.0);
	glVertex2d(fx, fy + fheight);
	glEnd();
	glColor4f(1, 1, 1, 1);
	//	glBindTexture(GL_TEXTURE_2D, 0);
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

	//glutSwapBuffers();
}
float Distance(float x1, float y1, float x2, float y2)
{
	return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}
void Pixels2Cell(int px, int py, int& cx, int& cy)
{

}
void Cell2Pixels(int cx, int cy, int& px, int& py)
// converts the cell coordinates to pixel coordinates...
{

}
void Generate_Random_arr()
{
	srand(time(NULL));//This function will give different random numbers every time.
		for (int rows = 0; rows < 10; rows++)
		{
			for (int cols = 0; cols < 15; cols++)
			{
				arr[rows][cols] = rand() % 6 + 1;//Random numbers from 1 to 6 will be generated on the indices of arr.
			}
		}
		arr[5][7] == 7;
}
void Display_Random_arr()
{
	cout << endl;
	generate_Random();
	cout << "arr after checking: " << endl;
	for (int rows = 0; rows < 10; rows++)
	{
		for (int cols = 0; cols < 15; cols++)
		{
			
			if (rows == 5 && cols == 4)
			{
				arr[5][4] = 6;
				cout << arr[5][4] << " ";//It will show the matrix after checking.
			}
			else
				cout << arr[rows][cols] << " ";//It will show the matrix after checking.
		}
		
		cout << endl;
	}
}
void Display_Random_arr2()
{
	cout << endl;
	cout << "arr after checking: " << endl;
	for (int rows = 0; rows < 10; rows++)
	{
		for (int cols = 0; cols < 15; cols++)
		{
			cout << arr[rows][cols] << " ";//It will show the matrix after checking.
		}
		cout << endl;
	}
}
void generate_Random()
{
	for (int rows = 0; rows < 10; rows++)
	{
		for (int cols = 0; cols < 15; cols++)
		{
			arr[5][4] == 6;
			bool check2 = 1;
			bool check = false;
			while (!check)
			{
				check = true;
				if ((arr[rows][cols] == arr[rows][cols + 1] && arr[rows][cols ] == arr[rows][cols + 2]) ||
					(arr[rows][cols] == arr[rows + 1][cols] && arr[rows ][cols] == arr[rows + 2][cols]) ||
					(arr[rows][cols] == arr[rows ][cols-1] && arr[rows][cols] == arr[rows][cols - 2])||
					(arr[rows][cols] == arr[rows - 1][cols] && arr[rows ][cols] == arr[rows  -2][cols]))
				{
					check = false;
					int c = ' ';
					arr[rows][cols] = rand() % 6 + 1;
				}

				if (!check)
					check2 = 0;
			}
			if (!check2)
			{
				rows = 0; cols = -1;
			}
		}
	}
	
}
void Display_Symbols()
{
	int rows = 0;
	for (int i = 10; i < 610; i = i + 60)
	{
		int cols = 0;
		for (int j = 10; j < 910; j = j + 60)
		{
			if (arr[rows][cols] == 1)
				DrawCookie(CK_BISCUIT, j, i, cwidth, cheight);//It will draw biscuit symbol when element is 1 in arr

			else if (arr[rows][cols] == 2)
				DrawCookie(CK_CUPCAKE, j, i, cwidth, cheight);//It will draw cupcake symbol when element is 2 in arr

			else if (arr[rows][cols] == 3)
				DrawCookie(CK_DONUT, j, i, cwidth, cheight);//It will draw donut symbol when element is 3 in arr

			else if (arr[rows][cols] == 4)
				DrawCookie(CK_BURGER, j, i, cwidth, cheight);//It will draw burger symbol when element is 4 in arr

			else if (arr[rows][cols] == 5)
				DrawCookie(CK_STAR, j, i, cwidth, cheight);//It will draw star star symbol when element is 5 in arr

			else if (arr[rows][cols] == 6)
				DrawCookie(CK_CROISSONT, j, i, cwidth, cheight);//It will draw croissont symbol when element is 6 in arr
			else if(arr[rows][cols]==6)
				DrawCookie(CK_CROISSONT, j, i, cwidth, cheight);

			cols++;
		}
		rows++;
	}
	return;
}
void DisplayFunction() 
{
	ifstream readscore;
	readscore.open("highest_score.txt");

	if (!readscore.is_open())
	{
		cout << "Error occur while opening File.\n"; return;
	}
	getline(readscore, highest);
	high = stoi(highest);
	readscore >> highname;
	readscore.close();
	// set the background color using function glClearColor.
	// to change the background play with the red, green and blue values below.
	// Note that r, g and b values must be in the range [0,1] where 0 means dim red and 1 means pure red and so on.
	//#if 0
	glClearColor(1 , 1.0, 	1.0 , 0 ); // Red==Green==Blue==1 --> White Colour
	glClear(GL_COLOR_BUFFER_BIT); //Update the colors

	// #----------------- Write your code here ----------------------------#
	//write your drawing commands here or call your drawing functions...
	Display_Symbols();//I have defined this function above.
	// draw scores, level, moves etc..;
	DrawString(width / 2 - 450, height - 45, width, height,
		"Score " + Num2Str(score), colors[WHITE]);
	DrawString(width / 2 + 250, height - 45, width, height,
		"Remaining moves " + Num2Str(moves), colors[WHITE]);
	DrawString(width / 2 + 250, height - 20, width, height,
		"Highest score is " + Num2Str(high), colors[WHITE]);
	DrawString(width / 2-20 , height - 18, width, height,
		"Time left " + Num2Str(60-lastframe), colors[BLACK]);
	DrawString(width / 2 - 450, height - 20, width, height,
		"PLAYER: " + name, colors[DARK_ORCHID]);

	// #----------------- Write your code till here ----------------------------#
	// do not modify below this
	glutSwapBuffers(); // do not modify this line..
	glutPostRedisplay();
}
/* Function sets canvas size (drawing area) in pixels...
*  that is what dimensions (x and y) your game will have
*  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
* */
void SetCanvasSize(int width, int height) 
{
	/*glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.*/
}

/*This function is called (automatically) whenever any non-printable key (such as up-arrow, down-arraw)
* is pressed from the keyboard
*
* You will have to add the necessary code here when the arrow keys are pressed or any other key is pressed...
*
* This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
* program coordinates of mouse pointer when key was pressed.
*
* */

void NonPrintableKeys(int key, int x, int y)
{
	if (key == GLUT_KEY_LEFT) // GLUT_KEY_LEFT is constant and contains ASCII for left arrow key // ) 
	{
		// what to do when left key is pressed...
		cout << "left arrow key pressed" << endl;
		if (yaxis > 0) 
		{
			// Swap current cookie with the one on the right
			int temp = arr[xaxis][yaxis];
			arr[xaxis][yaxis] = arr[xaxis][yaxis - 1];
			arr[xaxis][yaxis - 1] = temp;
			yaxis--;
		}
	}
	else if (key == GLUT_KEY_RIGHT) // GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key // )
	{
			cout << "right arrow key pressed" << endl;
			if (yaxis < 14) 
			{
				// Swap current cookie with the one on the right
				int temp = arr[xaxis][yaxis];
				arr[xaxis][yaxis] = arr[xaxis][yaxis + 1];
				arr[xaxis][yaxis + 1] = temp;
				yaxis++; // Update x-axis position of selected cookie
			}

	}
	else if (key == GLUT_KEY_UP )// GLUT_KEY_UP is constant and contains ASCII for up arrow key // )
	{
			cout << "Up arrow key pressed" << endl;
			if (xaxis < 9)
			{
				// Swap current cookie with the one on the right
				int temp = arr[xaxis][yaxis];
				arr[xaxis][yaxis] = arr[xaxis + 1][yaxis];
				arr[xaxis + 1][yaxis] = temp;
				xaxis++; // Update x-axis position of selected cookie
			}
	}
	else if (key == GLUT_KEY_DOWN )// GLUT_KEY_DOWN is constant and contains ASCII for down arrow key / /) 
	{
			cout << "Down arrow key pressed" << endl;
			if (xaxis > 0)
			{
				// Swap current cookie with the one on the left
				int temp = arr[xaxis][yaxis];
				arr[xaxis][yaxis] = arr[xaxis - 1][yaxis];
				arr[xaxis - 1][yaxis] = temp;
				xaxis--; // Update x-axis position of selected cookie
			}

	}
	/* This function calls the Display function to redo the drawing. Whenever you need to redraw just call
	* this function*/
	/*
	glutPostRedisplay();
	*/
}
/*This function is called (automatically) whenever your mouse moves within inside the game window
*
* You will have to add the necessary code here for finding the direction of shooting
*
* This function has two arguments: x & y that tells the coordinate of current position of move mouse
*
* */

void MouseMoved(int x, int y) 
{
	cout << "Current Mouse Coordinates X=" << x << " Y= " << height - y << endl;
	glutPostRedisplay();
}

/*This function is called (automatically) whenever your mouse button is clicked witin inside the game window
*
* You will have to add the necessary code here for swapping, etc.
*
* This function has four arguments: button (Left, Middle or Right), state (button is pressed or released),
* x & y that tells the coordinate of current position of move mouse
*
* */
int matchcookies(int arr[10][15], int& i, int& j, bool& axis)
{
	int numberofcookies = 0;
	axis = true;
	for (i = 0; i < 10; i++) {
		for (j = 0; j < 15; j++) {
			for (int k = 0; k + i < 10; k++)
			{
				if (arr[i + k][j] == arr[i][j])
				{
					numberofcookies++;
	
			    }
				else break;
			}
			if (numberofcookies >= 3) 
			{
				axis = true;  
			}
			else numberofcookies = 0;
			for (int k = 0; k + j < 15; k++)
			{
				if (arr[i][j + k] == arr[i][j])
				{
					numberofcookies++;

				}
				else break;
			}
			if (numberofcookies >= 3) 
			{

				axis = false; break;
			}
			else numberofcookies = 0;
		}
		if (numberofcookies >= 3)break;
	}
	return numberofcookies;
}
bool checkcombinations(int arr[10][15], int i, int j) 
{
	bool bottomcandies = i + 2 < 10 && arr[i][j] == arr[i + 1][j] && arr[i + 2][j] == arr[i][j];
	bool sidecandies = j + 2 < 15 && arr[i][j + 1] == arr[i][j] && arr[i][j + 2] == arr[i][j];

	return !(bottomcandies || sidecandies);
}

void crash_candies()
{
	bool axis;
	int i; int j;
	int numberofcookies = matchcookies(arr, i, j, axis);
	int k;
	for (k = 0; k < numberofcookies; k++) 
	{
		Beep(500, 100);
		if (axis)
		{
			arr[i + k][j] = 10;
		}
		else arr[i][j + k] = 10;
	}
	score = score + numberofcookies * 10;

}
void MouseClicked(int button, int state, int x, int y) 
{
	if (button == GLUT_LEFT_BUTTON) // dealing only with left button
	{
		counter++;
		bool check = 0;

		int mr1, mc1;
		for (mr1 = 9; mr1 >= 0; mr1--) {
			for (mc1 = 0; mc1 < 15; mc1++) {
				if (arr[mr1][mc1] == 6) {
					break;
				}
			}
			if (arr[mr1][mc1] == 6) {
				break;
			}
		}

		if (counter % 2 != 0)
		{
			xaxis = x / 60;
			yaxis = (height - y) / 60;
			cout << 'd' << xaxis << " " << yaxis << "\n";
		}
		else
		{
			xaxis2 = x / 60;
			yaxis2 = (height - y) / 60;
			cout << 's' << xaxis2 << " " << yaxis2 << "\n\n";
			if (((yaxis2 == yaxis + 1 || yaxis2  == yaxis -1) && (xaxis2 == xaxis))
				|| ((xaxis2  == xaxis + 1 || xaxis2 == xaxis - 1) && (yaxis2 == yaxis)))
				check = 1;
			if (xaxis2 < 0 || xaxis2 > 14 || yaxis2 < 0 || yaxis2 > 9 || xaxis < 0 || xaxis>14 || yaxis < 0 || yaxis>9) 
			{
				check = 0;
				cout << "cannot move\n";
			}
			if (check)
			{
				int temp = arr[yaxis2][xaxis2];
				arr[yaxis2][xaxis2] = arr[yaxis][xaxis];
				arr[yaxis][xaxis] = temp;
			}
			else cout << "Invalid \n";
		}
		if (state == GLUT_DOWN && gamestate == Ready)
		{
			cout << "Mouse down!" << endl;
		}
		if (state == GLUT_UP && gamestate == Ready && check) 
		{
			bool nocombinations;
			for (int rows = 0; rows < 10; rows++)
			{
				for (int cols = 0; cols < 15; cols++)
				{
					nocombinations = checkcombinations(arr, rows, cols);
					if (!nocombinations)
					{
						break;
					}
				}
				if (!nocombinations)
					break;
			}

			int masterrow, mastercol;
			for (masterrow = 9; masterrow >= 0; masterrow--) {
				bool br = false;
				for (mastercol = 0; mastercol < 15; mastercol++) {
					if (arr[masterrow][mastercol] == 6) {
						if (masterrow != mr1 || mastercol != mc1) {
							for (int i = 0; i <= 9; i++) {
								arr[i][mastercol] = 10;
							}
							for (int i = 0; i < 15; i++) {
								arr[masterrow][i] = 10;
							}
							score += 25;
							Beep(5000, 100);
							br = true;
							break;
						}
					}
				}
				if(br)
					break;
			}

			if (nocombinations)
			{
				cout << "Invalid move.\n";
				int temp = arr[yaxis2][xaxis2];
				arr[yaxis2][xaxis2] = arr[yaxis][xaxis];
				arr[yaxis][xaxis] = temp;
			}
			else {
				moves--;
				bool nocombinations;
				do {
					crash_candies();
					for (int i = 9; i > -1; i--)
					{
						for (int j = 0; j < 15; j++) 
						{
							if (arr[i][j] == 10)
							{
								if (i < 9)
								{
									swap(arr[i][j], arr[i + 1][j]);
								}
								else if (i == 9)
								{
									bool checkmaster = false;
									arr[i][j] = rand() % 6 + 1;
									
									for (int k = 9; k >= 0; k--) {
										for (int l = 0; l < 15; l++) {
											if (arr[k][l] == 6)
												checkmaster = true;
										}
									}
									if (!checkmaster)
										arr[i][j] = 6;
								}
							}
						}
					}
					for (int i = 0; i < 10; i++)
					{
						for (int j = 0; j < 15; j++) 
						{
							nocombinations = checkcombinations(arr, i, j);
							if (!nocombinations) 
								break;
						}
						if (!nocombinations) 
							break;
					}
				} while (!nocombinations);
			}Display_Random_arr2();
		}
	}
	
	else if (button == GLUT_RIGHT_BUTTON) // dealing with right button
	{

	}
	glutPostRedisplay();
	ofstream writehighestscore;
	writehighestscore.open("highest_score.txt");

	if (!writehighestscore.is_open()) 
	{
		cout << "Error occurring while opening.\n";
	}
	if (score > high) 
	{
		writehighestscore << score<<endl;
		writehighestscore << name << endl;
	}
	else
	{
		writehighestscore << highest<<endl;
		writehighestscore << highname;
	}
	writehighestscore.close();
	glutPostRedisplay();
	if (moves == 0)
	{
		moves = 0;
		Sleep(4000);
		exit(-1);
	}
}
/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
* is pressed from the keyboard
* This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
* program coordinates of mouse pointer when key was pressed.
* */
void PrintableKeys(unsigned char key, int x, int y)
{
	if (key == KEY_ESC/* Escape key ASCII*/) 
	{
		exit(1); // exit the program when escape key is pressed.
	}
}

/*
* This function is called after every 1000.0 milliseconds
* (FPS is defined on in the beginning).
* You can use this function to animate objects and control the
* speed of different moving objects by varying the constant FPS.
*
* */
float dt = 0;
void Timer(int m)
{
	dt = (m - lastframe) / 1000.0;
	lastframe = m;
	if (lastframe == 60)
	{
		exit(-1);
	}
	// dt is time elapsed between two frames..
	glutPostRedisplay();

	// implement your functionality here

	glutTimerFunc(1000, Timer, m + 1);
}
/*
* our gateway main function
* */

int main(int argc, char* argv[])
{
	char b = 'a';
	PlaySound(TEXT("jjds.wav"), NULL, SND_FILENAME | SND_SYNC);
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(h, 14);
	cout << endl << endl << endl << endl << endl << endl;
	cout << "\t\t\t\t\t WELCOME TO COOKIE CRUSH\n";
	Sleep(2000);
	system("CLS");
	SetConsoleTextAttribute(h, 14);
	cout << endl << endl << endl << endl << endl << endl;
	cout << setw(40) << "GAME MENU" << endl;
	cout << setw(42) << "1.Play Game" << endl;
	cout << setw(40) << "2.Credits" << endl;
	cout << setw(45) << "3.Instructions" << endl;
	cout << setw(46) << "4.Highest Score" << endl;
	cout << setw(37) << "5.Quit" << endl;
	int choice;
	cout << setw(50) << "Enter your choice  "; cin >> choice;
	while (choice < 0 || choice >5)
	{
		cout << "Invalid choice "; cin >> choice;
	}
	Sleep(1000);
	int a = 2;
	while (a==2)
	{
		switch (choice)
		{
			case 1:
			{

				cout << "Enter your name = "; cin >> ws;
				getline(cin, name);
			InitRandomizer(); // seed the random number generator...
			//Write your code here for filling the canvas with different Cookies. You can use the GetCookie function for getting the random shaped cookies

			glutInit(&argc, argv); // initialize the graphics library...

			glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
			glutInitWindowPosition(50, 50); // set the initial position of our window
			glutInitWindowSize(width, height); // set the size of our window
			glutCreateWindow("Cookie Crush"); // set the title of our game window
			//SetCanvasSize(width, height); // set the number of pixels...

			// Load the textures from the file..;
			RegisterTextures();
			// Register your functions to the library,
			// you are telling the library names of function to call for different tasks.

			glutDisplayFunc(DisplayFunction); // tell library which function to call for drawing Canvas.
			glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
			glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
			glutMouseFunc(MouseClicked);

			//// This function tells the library to call our Timer function after 1000.0 milliseconds...
			glutTimerFunc(1000, Timer, 0);

			//// now handle the control to library and it will call our registered functions when
			//// it deems necessary...
			Generate_Random_arr();
			Display_Random_arr();
			glutMainLoop();
			break;
			}
			case 2:
			{
			system("CLS");
			b = ' ';
			while (b == ' ')
			{
				if (GetAsyncKeyState(VK_ESCAPE))
				{
					b = 'a';
					break;
				}
				SetConsoleTextAttribute(h, 14);
				cout << endl << endl << endl << endl << endl << endl;
				cout << setw(40) << "CREDITS\n" << endl;
				cout << setw(61) << "Muhammad Ali Ashraf 23F-0521\n" << endl;
				cout << setw(62) << "Raja Sharjeel Ashraf 23F-0597\n" << endl;
				cout << setw(53) << "Press ESC to go back." << endl;
				Sleep(1000);
				system("CLS");
			}
			break;
			}
			case 3:
			{
			system("CLS");
			b = ' ';
			while (b == ' ')
			{
				if (GetAsyncKeyState(VK_ESCAPE))
				{
					b = 'a';
				}
				SetConsoleTextAttribute(h, 14);
				cout << endl << endl << endl << endl << endl << endl;
				cout << setw(40) << "Instructions" << endl;
				cout << setw(40) << "How to Play:" << endl;
				cout << setw(37) << "GamePlay:" << endl;
				cout << setw(65) << "1. First you have to press right key\n" << setw(64) << "of your mouse on the targeted candy." << endl;
				cout << setw(63) << "2. When Player Swipe Candy and No\n " << setw(67) << "Combinations found,Candy will not swipe." << endl;
				cout << setw(80) << "3. If condition Matches Upper Candies Will move down" << endl;
				cout << setw(67) << "4. new Candies will be generated above." << endl;
				cout << setw(51) << " Press ESC for go back.." << endl;
				Sleep(1000);
				system("CLS");
				SetConsoleTextAttribute(h, 7);
			}
			break;
			}
			case 4:
			{
				ifstream readscore;
				readscore.open("highest_score.txt");

				if (!readscore.is_open())
				{
					cout << "Error occurring while opening.\n";
				}
				while (getline(readscore, reading)) {
					high = stoi(reading);
					getline(readscore, copyname);
					
				}
				readscore.close();
			system("CLS");
			b = ' ';
			while (b == ' ')
			{
				if (GetAsyncKeyState(VK_ESCAPE))
				{
					b = 'a';
				}
				SetConsoleTextAttribute(h, 14);
				cout << endl << endl << endl << endl << endl << endl;
				cout << setw(40) << "High Achiever " << copyname << endl;
				cout << setw(40) << "Highest score is " << high<< endl;
				cout << setw(46) << " Press ESC for go back.." << endl;
				Sleep(1000);
				system("CLS");
			}
			break;
			}
			case 5:
			{
			system("CLS");
			SetConsoleTextAttribute(h, 14);
			cout << endl << endl << endl << endl << endl << endl;
			cout << "\t\t\t\t\tSEE YOU SOON.\n\t\t\t\t\t Good Bye";
			Sleep(3000);
			a = 1;
			break;
			}
		}
		if (a == 1)
		{
			continue;
		}
		system("CLS");
		SetConsoleTextAttribute(h, 14);
		cout << endl << endl << endl << endl << endl << endl;
		cout << setw(40) << "GAME MENU" << endl;
		cout << setw(42) << "1.Play Game" << endl;
		cout << setw(40) << "2.Credits" << endl;
		cout << setw(45) << "3.Instructions" << endl;
		cout << setw(46) << "4.Highest Score" << endl;
		cout << setw(37) << "5.Quit" << endl;
		cout << setw(50) << "Enter your choice  "; cin >> choice;
		while (choice < 0 || choice >5)
		{
			cout << "Invalid choice "; cin >> choice;
		}
	}
	return 1;
}
#endif