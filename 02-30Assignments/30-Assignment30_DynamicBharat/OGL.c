/*
 * ------------------------------------------------------------- 8.Dynamic BHARAT ---------------------------------------------------------
 * Shri Ganeshay Namah
 * 8.Dynamic BHARAT -
 * 	
 */

// header files- all this headers files are just like #include<GL/freeglut.h>
#include<windows.h>
#include<stdio.h> // no need alredy sub included in <windows.h>. but file I/O functions declared in this
#include<stdlib.h> // for exit(0)
#define _USE_MATH_DEFINES
#include<math.h>

// OpenGL related header files
#include<gl/GL.h>

// my header file
#include "OGL.h"
#include "..\00-Common\Letters.h"

// Link with OpenGL import lib
// or link.exe OGL.obj User32.lib GDI32.lib opengl32.lib /SUBSYSTEM:WINDOWS
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "winmm.lib")

// MACROS
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define EPSILON 0.00001f

// global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM); // declaration
void drawBharat(float startX, float startY);

// global variable declarations
HWND ghwnd = NULL;
HDC ghdc = NULL; // Device Context Handle
HGLRC ghrc = NULL; // Graphic Lib Rendering Context Handle
BOOL bFullScreen = FALSE;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev; // previous placement
FILE* gpFile = NULL;

BOOL bActiveWindow = FALSE;
BOOL bEscapeKeyIsPressed = FALSE;
GLfloat angle = 0.0f;

GLfloat ppp_lettersMovemetPointX = -1.50f;
GLfloat ppp_lettersMovemetPointY = 0.0f;
char ppp_selectedLetterForMovement = 'B';
GLfloat gPointX = -0.905f;
GLfloat gPointY = 0.0f;

int gPlanePhase = 0;
GLfloat gPlaneOrbitAngle = 90.0f;
GLfloat gPlaneMidX = -1.45f;
GLfloat gPlaneSpinX = 0.0f;
GLfloat gMidPlaneSpinZ = 0.0f;
GLfloat gLetterAlpha[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

// entry point function - freeglut call WinMin internally inisde its main
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow) // declarator
{

	//functions declarations (stub functions) 
	int Initialize(void); // initialize all variables
	void Uninitialize(void);
	void Render(void); // Display/Draw/Render
	void Update(void); // Animation

	// variable declarations (local variables)
	WNDCLASSEX wndclass; // WNDCLASSEX --> struct - inside glutInit(&args, argv);
	HWND hwnd = NULL;
	MSG msg; // MSG --> struct
	TCHAR szAppName[] = TEXT("RTR07-PPP"); // TEXT --> Macro
	BOOL bDone = FALSE; // game loop variable

	// code
	// we have to initialize 12 members of WNDCLASSEX struct
	// WNDCLASSEX struct initializatioon
	
	// Create Log File
	gpFile = fopen("Log.txt", "w"); // w -> write
	if(gpFile == NULL)
	{
		MessageBox(NULL, TEXT("Log file is not created!!! ERROR while creating"), TEXT("Error"), MB_OK);
		exit(0);
	}else
	{
		fprintf(gpFile, "--------------------------------------------- Log File ---------------------------------------------\n\n");
		fprintf(gpFile, "PPP: Program Started Successfully...\n");
	}

	wndclass.cbSize = sizeof(WNDCLASSEX);	// 1st member
	wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // CS_OWNDC -> fixed and nondiscardable window Device Context
	wndclass.cbClsExtra = 0; // 3rd
	wndclass.cbWndExtra = 0; // 4th
	wndclass.lpfnWndProc = WndProc; // 5th (function pointer)
	wndclass.hInstance = hInstance; // 6th
	wndclass.hbrBackground = (HBRUSH) GetStockObject(WHITE_BRUSH); // 7th // GETStockObject is first WIN32 API out of 3lack APIs.
	
	// My ICON
	wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYCHAKARAICON)); // 8th // 2nd WIN32
	
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW); // 9th // 3rd WIN32 API
	wndclass.lpszClassName = szAppName; // 10th
	wndclass.lpszMenuName = NULL; // 11th
	wndclass.hIconSm = LoadCursor(hInstance, MAKEINTRESOURCE(MYCHAKARAICON)); // 12th
							    
	// register above WNDCLASS - inside glutInit(&args, argv);
	RegisterClassEx(&wndclass); // 4th WIN32 API
	
	// Centering
	int iScreenWidth = GetSystemMetrics(SM_CXSCREEN); // System Metrix Count X Screen --> Width
	int iScreenHeight = GetSystemMetrics(SM_CYSCREEN); // System Metrix Count Y Screen --> Height

	/* glutInitWindowSize(800, 600); 
	glutInitWindowPosition(100, 100);
	glutCreateWindow("My First RTR-7 Program : 7.Static BHARAT");
	
	- CreateWindow(), ShowWindow(), UpdateWindow()
	*/

	// create the Window EX for exteded style
	hwnd = CreateWindowEx( // step 1: use extended style
		WS_EX_APPWINDOW, // step 1: APPWINDOW is special kind of window in the topmost window in z order (above taskbar)
		szAppName, 
		TEXT("My First RTR07 Window Program : 8.Dynamic BHARAT"), // glutCreateWindow("...")
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE, // in fullscreen if child, siblings window comes between so clip child windows
		(iScreenWidth / 2) - (WIN_WIDTH / 2),	// Window X Coordinate
		(iScreenHeight / 2) - (WIN_HEIGHT / 2),	// Window Y Coordinate
		WIN_WIDTH,	// Window Width 
		WIN_HEIGHT,  // Window Height
		NULL,
		NULL,
		hInstance,
		NULL
	); // 5th Win32 API it has 11 parameters

	// Set Global window handle
	ghwnd = hwnd;

	int iResult = Initialize();
	if(iResult != 0)
	{
		fprintf(gpFile, "PPP:WinMain():Initialize() function is failed \n");
		DestroyWindow(hwnd); // WM_DESTROY message send
		fprintf(gpFile, "PPP:WinMain():DestroyWindow() function called and WM_DESTROY message is sent \n");
		hwnd = NULL;
	}
	else
	{
		fprintf(gpFile, "PPP:WinMain():Initialize() function is success \n");
	}


	// show Window	
	ShowWindow(hwnd, iCmdShow); // 6th Win32 API
	
	// update Window to paint its background
	UpdateWindow(hwnd);

	SetForegroundWindow(hwnd);

	SetFocus(hwnd); // WM_SETFOCUS message is send
	fprintf(gpFile, "PPP:WinMain():SetFocus() function is called \n");

	// Game Loop
	while(bDone == FALSE)
	{
		if(PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if(msg.message == WM_QUIT)
			{
				bDone = TRUE;
			}
			else
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else
		{
			if(bActiveWindow == TRUE)
			{
				if(bEscapeKeyIsPressed == TRUE)
				{
					bDone = TRUE;
				}
		
				// Render/Draw only when window is Active
				Render(); // After escape one frame is allowed for smooth transition.

				// Update
				Update();
			}
		}
	}
	
	Uninitialize(); 

	return((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam) // declarator
{
	// function declarations
	void Resize(int, int);
	void Uninitialize(void);
	void ToggleFullScreen(void);
	

	// code
	switch(iMsg)
	{
		case WM_CREATE:
			fprintf(gpFile, "PPP:WndProc() WM_CREATE: window created successfully...\n");
			memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT)); // set all parameters to 0;
			wpPrev.length = sizeof(WINDOWPLACEMENT); // lenght is initialized to sizeof(WINDOWPLACEMENT)
			break;
		case WM_SETFOCUS:
			bActiveWindow = TRUE;
			fprintf(gpFile, "PPP:WndProc() WM_SETFOCUS: message and bActiveWindow = %d \n", bActiveWindow);
			break;
		case WM_KILLFOCUS:
			bActiveWindow = FALSE;
			fprintf(gpFile, "PPP:WndProc() WM_KILLFOCUS: message and bActiveWindow = %d \n", bActiveWindow);
                        break;
		case WM_SIZE:
			Resize(LOWORD(lParam), HIWORD(lParam));
			fprintf(gpFile, "PPP:WndProc() WM_SIZE: message \n");
                        break;
		case WM_KEYDOWN: // key press message
                        switch(wParam)
			{
				case VK_ESCAPE: // virtual key code
					bEscapeKeyIsPressed = TRUE;
					fprintf(gpFile, "PPP:WndProc() WM_KEYDOWN: VK_ESCAPE key pressed\n");
					break;
				default:
					break;				
			}
                        break;
		case WM_CHAR: // alphabate press message
			switch(wParam)
			{
				case 'F':
				case 'f':
					fprintf(gpFile, "PPP:WndProc() WM_CHAR: F/f key pressed\n");
					if(!bFullScreen)
					{
						ToggleFullScreen();
						bFullScreen = TRUE;
					}else
					{
						ToggleFullScreen();
						bFullScreen = FALSE;
					}
					break;
				default:
					break;
			}
			break;
		case WM_CLOSE:
			fprintf(gpFile, "PPP:WndProc() WM_CLOSE: message created\n");
			Uninitialize();
			break;
		case WM_DESTROY:
			fprintf(gpFile, "PPP:WndProc() WM_DESTROY: message created\n");
			PostQuitMessage(18);
			break;
		default:
			break;
	}
	return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void ToggleFullScreen()
{
	// variable declarations
	MONITORINFO mi;

	// code
	if(!bFullScreen) // step 2
	{
		dwStyle = GetWindowLong(
				ghwnd, // global handle
				GWL_STYLE // 
		); // step 3: Get current window style

		// OR
		// GetWindowLongPtr(...) // new way

		if(dwStyle & WS_OVERLAPPEDWINDOW) // step 4: check WS_OVERLAPPEDWINDOW is present 
		{
			memset(&mi, 0, sizeof(MONITORINFO));
			mi.cbSize = sizeof(MONITORINFO);
			// step 5 and 6: Get current window placement and monitor info
			if(GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				// MONITORINFOF_PRIMARY -> primary monitor in case you have more monitor.
				// MonitorFromWindow return HMONITOR, GetWindowPlacement and GetMonitorInfo retrun bool
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW); // step 8: remove WS_OVERLAPPEDWINDOW
				//step 9:
				SetWindowPos(
					ghwnd, // which window
					HWND_TOP, // how
					mi.rcMonitor.left, // x coordinate
					mi.rcMonitor.top, // y coordinate
					(mi.rcMonitor.right - mi.rcMonitor.left), // width
					(mi.rcMonitor.bottom - mi.rcMonitor.top), // height
					SWP_NOZORDER | SWP_FRAMECHANGED // z order do not adject | frame changed (NC area also)
				);
			}
		}
		ShowCursor(FALSE); // step 10: hide cursor
	}
	else // step 12: already full screen
	{
		SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW); 

		SetWindowPlacement(ghwnd, &wpPrev);

		SetWindowPos(
			ghwnd,
			HWND_TOP,
			0, // if we call SetWindowPlacement then no need to give coordinates
			0,
			0,
			0,
			SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED
			// SWP_NOMOVE -> no not disturb placement given by SetWindowPlacement
			// SWP_NOSIZE -> do not change size
			// SWP_NOOWNERZORDER -> tooptip , dialog boxes are owned window
		);

		ShowCursor(TRUE);
	}
}

// stub functions
int Initialize()
{
	// function declarations
	void Resize(int, int);

	// variable declarations
	PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex;

	// code
	// fprintf(gpFile, "PPP:Initialize() function called... \n");
	memset(&pfd, 0, sizeof(PIXELFORMATDESCRIPTOR));
	// or 
	// ZeroMemory(&pfd, sizeof(PIXELFORMATDESCRIPTOR)); Win32 API

	// mapping glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR); // n -> short
	pfd.nVersion = 1; // convention always 1
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER; // PFD_DRAW_TO_WINDOW -> To Draw on Window | PFD_SUPPORT_OPENGL -> OpenGL la suppored | PFD_DOUBLEBUFFER -> faster and more realistic (chota battachan)
	pfd.iPixelType = PFD_TYPE_RGBA; // R G B Alpha type 32 bit pixel
	pfd.cRedBits = 8; // c-> count
	pfd.cGreenBits = 8;
	pfd.cBlueBits = 8;
	pfd.cAlphaBits = 8;

	// get Specialist
	ghdc = GetDC(ghwnd);

	if(ghdc == NULL)
	{
		return (-1); // fail
	}

	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd); // 1 based indexing, if 0 then it is failed to get index
	if(iPixelFormatIndex == 0) 
	{
		return (-2); // fail
	}

	if(SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		return (-3); // fail
	}

	// WGL (Windows Graphic Library) -> Bridging API
	ghrc = wglCreateContext(ghdc);
	if(ghrc == NULL)
	{
		return (-4); // fail
	}

	if(wglMakeCurrent(ghdc, ghrc) == FALSE)
	{
		return (-5); // fail
	}

	// Enable Depth
	glShadeModel(GL_SMOOTH); // Smooth Shading Model
	glClearDepth(1.0f); // set every value in Depth Buffer to 1.0f
	glEnable(GL_DEPTH_TEST); // enable Depth Test
	glDepthFunc(GL_LEQUAL); // L- Less Than EQUAL test
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// OpenGL
	// Choose Screen Clear Color as Black
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // RGBA 2^16 shades

	// play sound
	PlaySound(
		MAKEINTRESOURCE(IDWAVE_ANAAMVEERAJITHEJAHALA),
		GetModuleHandle(NULL),
		SND_RESOURCE | SND_ASYNC | SND_LOOP
	);

	// Worm Up resize Call
	Resize(WIN_WIDTH, WIN_HEIGHT);

	return (0); // success
}

void Resize(int width, int height)
{
	// code
	fprintf(gpFile, "PPP:Resize() function called... \n");
	if(height <= 0)
	{
		height = 1; // ignore -ve height because to avoid infinity in divide by 0
	}
	glViewport(0, 0, (GLsizei)width, (GLsizei)height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
}

void drawBharat(float startX, float startY)
{
	// variable declarations
	float currentX    = startX;
	gPointY = startY;
	float charSpacing = 0.070f;
	glPushMatrix();

	// code
	// 'B'
	gLetterColorAlpha = gLetterAlpha[0];
	if(ppp_selectedLetterForMovement == 'B')
		drawB(ppp_lettersMovemetPointX, startY);
	else
		drawB(currentX, startY);
	currentX += 0.24f + charSpacing;
	glPopMatrix();

	glPushMatrix();
	// 'H'
	gLetterColorAlpha = gLetterAlpha[1];
	if(ppp_selectedLetterForMovement == 'H')
		drawH(ppp_lettersMovemetPointX, ppp_lettersMovemetPointY);
	else if(ppp_selectedLetterForMovement != 'B')
		drawH(currentX, startY);
	currentX += 0.24f + charSpacing;
	glPopMatrix();

	// 'A'
	glPushMatrix();
	gLetterColorAlpha = gLetterAlpha[2];
	if(ppp_selectedLetterForMovement == 'A')
		drawA(ppp_lettersMovemetPointX, ppp_lettersMovemetPointY);
	else if(ppp_selectedLetterForMovement != 'B' && ppp_selectedLetterForMovement != 'H')
		drawA(currentX, startY);
	currentX += 0.25f + charSpacing;
	glPopMatrix();

	// 'R'
	glPushMatrix();
	gLetterColorAlpha = gLetterAlpha[3];
	if(ppp_selectedLetterForMovement == 'R')
		drawR(ppp_lettersMovemetPointX, ppp_lettersMovemetPointY);
	else if(ppp_selectedLetterForMovement != 'B' && ppp_selectedLetterForMovement != 'H' && ppp_selectedLetterForMovement != 'A')
		drawR(currentX, startY);
	currentX += 0.24f + charSpacing;
	glPopMatrix();

	// 'A'
	glPushMatrix();
	gLetterColorAlpha = gLetterAlpha[4];
	if(ppp_selectedLetterForMovement == 'Z')
		drawA(ppp_lettersMovemetPointX, ppp_lettersMovemetPointY);
	else if(ppp_selectedLetterForMovement != 'B' && ppp_selectedLetterForMovement != 'H' && ppp_selectedLetterForMovement != 'A' && ppp_selectedLetterForMovement != 'R')
		drawA(currentX, startY);
	currentX += 0.25f + charSpacing;
	glPopMatrix();

	// 'T'
	glPushMatrix();
	gLetterColorAlpha = gLetterAlpha[5];
	if(ppp_selectedLetterForMovement == 'T')
		drawT(ppp_lettersMovemetPointX, ppp_lettersMovemetPointY);
	else if(ppp_selectedLetterForMovement != 'B' && ppp_selectedLetterForMovement != 'H' && ppp_selectedLetterForMovement != 'A' && ppp_selectedLetterForMovement != 'R' && ppp_selectedLetterForMovement != 'Z')
		drawT(currentX, startY);
	glPopMatrix();
}

void drawFighterJetTejasMK2()
{
	GLuint TOTAL_RINGS = 12;
	GLfloat zTip = 0.60f;
	GLfloat zBase = -0.60f;
	GLfloat rBase = 0.20f;
	GLfloat yDroop = -0.05f;

	GLfloat z, radius, yCenter, xRingFirst, yRingFirst, zRingFirst;
	glColor3f(0.15f, 0.15f, 0.17f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(0.0f, yDroop, zTip);
	{
		GLfloat t = 1.0f / (GLfloat)TOTAL_RINGS;

		// Nose Cone
		z = zTip - t * (zTip - zBase);
		radius = rBase * sin(t * (M_PI/2.0f));
		yCenter = yDroop * (1 - t) * (1 - t);

		GLfloat xRing, yRing;
		// Generating the 3D Points on Each Ring
		for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.1f)
		{
			xRing = radius * cos(angle);
			yRing = yCenter + radius * sin(angle);
			if(angle == 0.0f)
			{
				xRingFirst = xRing;
				yRingFirst = yRing;
				zRingFirst = z;
			}
			glVertex3f(xRing, yRing, z);
		}
		glVertex3f(xRingFirst, yRingFirst, zRingFirst);
	}
	glEnd();

	// Part 2: Curved Body (Triangle Strip connecting Ring i to Ring i + 1)
	for(GLuint i = 1; i < TOTAL_RINGS; i++)
	{
		if(i < TOTAL_RINGS / 2)
			glColor3f(0.15f, 0.15f, 0.17f);
		else
			glColor3f(0.55f, 0.57f, 0.60f);

		GLfloat t1 = i / (GLfloat)TOTAL_RINGS;
		GLfloat t2 = (i + 1) / (GLfloat)TOTAL_RINGS;

		GLfloat z1 = zTip - t1 * (zTip - zBase);
		GLfloat radius1 = rBase * sinf(t1 * ((GLfloat)M_PI / 2.0f));
		GLfloat yCenter1 = yDroop * (1.0f - t1) * (1.0f - t1);

		GLfloat z2 = zTip - t2 * (zTip - zBase);
		GLfloat radius2 = rBase * sinf(t2 * ((GLfloat)M_PI / 2.0f));
		GLfloat yCenter2 = yDroop * (1.0f - t2) * (1.0f - t2);

		GLfloat xRing1, yRing1, zRing1, xRing2, yRing2, zRing2;
		GLfloat xRing1First, yRing1First, zRing1First, xRing2First, yRing2First, zRing2First;

		glBegin(GL_TRIANGLE_STRIP);
		for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.1f)
		{
			xRing1 = radius1 * cos(angle);
			yRing1 = yCenter1 + radius1 * sin(angle);
			zRing1 = z1;

			xRing2 = radius2 * cos(angle);
			yRing2 = yCenter2 + radius2 * sin(angle);
			zRing2 = z2;

			if(angle == 0.0f)
			{
				xRing1First = xRing1;
				yRing1First = yRing1;
				zRing1First = zRing1;

				xRing2First = xRing2;
				yRing2First = yRing2;
				zRing2First = zRing2;
			}

			glVertex3f(xRing1, yRing1, zRing1);
			glVertex3f(xRing2, yRing2, zRing2);
		}
		glVertex3f(xRing1First, yRing1First, zRing1First);
		glVertex3f(xRing2First, yRing2First, zRing2First);
		glEnd();
	}

	// Pitot Tube
	{
		GLfloat zPitotBase = 0.58f;
		GLfloat zPitotTip = 0.90f;
		GLfloat rPitotBase = 0.012f;
		GLfloat rPitotTip = 0.003f;
		GLfloat x1First, y1First, x2First, y2First;

		glColor3f(0.75f, 0.75f, 0.78f);
		glBegin(GL_TRIANGLE_STRIP);
		for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.2f)
		{
			GLfloat x1 = rPitotBase * cosf(angle);
			GLfloat y1 = yDroop + rPitotBase * sinf(angle);
			GLfloat x2 = rPitotTip * cosf(angle);
			GLfloat y2 = yDroop + rPitotTip * sinf(angle);

			if(angle == 0.0f)
			{
				x1First = x1;
				y1First = y1;
				x2First = x2;
				y2First = y2;
			}

			glVertex3f(x1, y1, zPitotBase);
			glVertex3f(x2, y2, zPitotTip);
		}
		glVertex3f(x1First, y1First, zPitotBase);
		glVertex3f(x2First, y2First, zPitotTip);
		glEnd();

		glBegin(GL_TRIANGLE_FAN);
		glVertex3f(0.0f, yDroop, zPitotTip + 0.02f);
		for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.2f)
		{
			GLfloat x = rPitotTip * cosf(angle);
			GLfloat y = yDroop + rPitotTip * sinf(angle);
			if(angle == 0.0f)
			{
				x2First = x;
				y2First = y;
			}
			glVertex3f(x, y, zPitotTip);
		}
		glVertex3f(x2First, y2First, zPitotTip);
		glEnd();
	}

	// Main Fuselage (Body)
	GLuint TOTAL_FUSELAGE_RINGS = 12;
	GLfloat zFuselageStart = -0.60f;
	GLfloat zFuselageEnd = -3.40f;

	glColor3f(0.55f, 0.57f, 0.60f);
	for(GLuint i = 0; i < TOTAL_FUSELAGE_RINGS; i++)
	{
		GLfloat t1 = i / (GLfloat)TOTAL_FUSELAGE_RINGS;
		GLfloat t2 = (i + 1) / (GLfloat)TOTAL_FUSELAGE_RINGS;

		GLfloat z1 = zFuselageStart - t1 * (zFuselageStart - zFuselageEnd);
		GLfloat rx1 = 0.20f + 0.04f * sinf((GLfloat)M_PI * t1) - 0.03f * t1;
		GLfloat ry1 = 0.20f + 0.04f * sinf((GLfloat)M_PI * t1) - 0.03f * t1;
		GLfloat yCenter1 = 0.01f * sinf((GLfloat)M_PI * t1);

		GLfloat z2 = zFuselageStart - t2 * (zFuselageStart - zFuselageEnd);
		GLfloat rx2 = 0.20f + 0.04f * sinf((GLfloat)M_PI * t2) - 0.03f * t2;
		GLfloat ry2 = 0.20f + 0.04f * sinf((GLfloat)M_PI * t2) - 0.03f * t2;
		GLfloat yCenter2 = 0.01f * sinf((GLfloat)M_PI * t2);

		GLfloat xRing1, yRing1, zRing1, xRing2, yRing2, zRing2;
		GLfloat xRing1First, yRing1First, zRing1First, xRing2First, yRing2First, zRing2First;

		glBegin(GL_TRIANGLE_STRIP);
		for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.1f)
		{
			xRing1 = rx1 * cos(angle);
			yRing1 = yCenter1 + ry1 * sin(angle);
			zRing1 = z1;

			xRing2 = rx2 * cos(angle);
			yRing2 = yCenter2 + ry2 * sin(angle);
			zRing2 = z2;

			if(angle == 0.0f)
			{
				xRing1First = xRing1;
				yRing1First = yRing1;
				zRing1First = zRing1;

				xRing2First = xRing2;
				yRing2First = yRing2;
				zRing2First = zRing2;
			}

			glVertex3f(xRing1, yRing1, zRing1);
			glVertex3f(xRing2, yRing2, zRing2);
		}
		glVertex3f(xRing1First, yRing1First, zRing1First);
		glVertex3f(xRing2First, yRing2First, zRing2First);
		glEnd();
	}

	// Cockpit Canopy (Stretched Half-Ellipsoid)
	{
		GLuint TOTAL_CANOPY_RINGS = 10;
		GLfloat zCanopyCenter = -0.90f;
		GLfloat yCanopyBase = 0.14f;
		GLfloat rxCanopy = 0.13f;
		GLfloat ryCanopy = 0.19f;
		GLfloat rzCanopy = 0.55f;

		glColor3f(0.12f, 0.20f, 0.28f);
		for(GLuint i = 0; i < TOTAL_CANOPY_RINGS; i++)
		{
			GLfloat t1 = i / (GLfloat)TOTAL_CANOPY_RINGS;
			GLfloat t2 = (i + 1) / (GLfloat)TOTAL_CANOPY_RINGS;

			GLfloat phi1 = t1 * ((GLfloat)M_PI / 2.0f);
			GLfloat phi2 = t2 * ((GLfloat)M_PI / 2.0f);

			GLfloat y1 = yCanopyBase + ryCanopy * sinf(phi1);
			GLfloat s1 = cosf(phi1);
			GLfloat y2 = yCanopyBase + ryCanopy * sinf(phi2);
			GLfloat s2 = cosf(phi2);

			GLfloat x1First, z1First, x2First, z2First;
			glBegin(GL_TRIANGLE_STRIP);
			for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.1f)
			{
				GLfloat x1 = rxCanopy * s1 * cosf(angle);
				GLfloat z1 = zCanopyCenter + rzCanopy * s1 * sinf(angle);
				GLfloat x2 = rxCanopy * s2 * cosf(angle);
				GLfloat z2 = zCanopyCenter + rzCanopy * s2 * sinf(angle);

				if(angle == 0.0f)
				{
					x1First = x1;
					z1First = z1;
					x2First = x2;
					z2First = z2;
				}

				glVertex3f(x1, y1, z1);
				glVertex3f(x2, y2, z2);
			}
			glVertex3f(x1First, y1, z1First);
			glVertex3f(x2First, y2, z2First);
			glEnd();
		}
	}

	// Dorsal Spine (Tapered Half-Cylinder)
	{
		GLuint TOTAL_SPINE_RINGS = 8;
		GLfloat zSpineStart = -1.35f;
		GLfloat zSpineEnd = -3.35f;
		GLfloat ySpineBase = 0.15f;

		glColor3f(0.52f, 0.54f, 0.57f);
		for(GLuint i = 0; i < TOTAL_SPINE_RINGS; i++)
		{
			GLfloat t1 = i / (GLfloat)TOTAL_SPINE_RINGS;
			GLfloat t2 = (i + 1) / (GLfloat)TOTAL_SPINE_RINGS;

			GLfloat z1 = zSpineStart - t1 * (zSpineStart - zSpineEnd);
			GLfloat rx1 = 0.10f * (1.0f - 0.55f * t1);
			GLfloat ry1 = 0.12f * (1.0f - 0.50f * t1);

			GLfloat z2 = zSpineStart - t2 * (zSpineStart - zSpineEnd);
			GLfloat rx2 = 0.10f * (1.0f - 0.55f * t2);
			GLfloat ry2 = 0.12f * (1.0f - 0.50f * t2);

			glBegin(GL_TRIANGLE_STRIP);
			for(GLfloat angle = 0.0f; angle <= (GLfloat)M_PI + 0.05f; angle = angle + 0.1f)
			{
				GLfloat a = (angle > (GLfloat)M_PI) ? (GLfloat)M_PI : angle;
				glVertex3f(rx1 * cosf(a), ySpineBase + ry1 * sinf(a), z1);
				glVertex3f(rx2 * cosf(a), ySpineBase + ry2 * sinf(a), z2);
			}
			glEnd();
		}
	}

	// Twin Side Air Intakes
	for(int side = -1; side <= 1; side += 2)
	{
		GLfloat s = (GLfloat)side;
		GLfloat zF = -1.05f;
		GLfloat zB = -2.55f;
		GLfloat zRecess = -1.20f;
		GLfloat rim = 0.02f;

		GLfloat xInF = s * 0.15f;
		GLfloat xOutF = s * 0.33f;
		GLfloat yTopF = 0.08f;
		GLfloat yBotF = -0.14f;

		GLfloat xInB = s * 0.13f;
		GLfloat xOutB = s * 0.20f;
		GLfloat yTopB = 0.06f;
		GLfloat yBotB = -0.10f;

		GLfloat xInRim = s * (0.15f + rim);
		GLfloat xOutRim = s * (0.33f - rim);
		GLfloat yTopRim = yTopF - rim;
		GLfloat yBotRim = yBotF + rim;

		glBegin(GL_QUADS);
		glColor3f(0.50f, 0.52f, 0.55f);
		glVertex3f(xOutF, yTopF, zF);
		glVertex3f(xOutF, yBotF, zF);
		glVertex3f(xOutB, yBotB, zB);
		glVertex3f(xOutB, yTopB, zB);

		glVertex3f(xInF, yTopF, zF);
		glVertex3f(xOutF, yTopF, zF);
		glVertex3f(xOutB, yTopB, zB);
		glVertex3f(xInB, yTopB, zB);

		glVertex3f(xInF, yBotF, zF);
		glVertex3f(xOutF, yBotF, zF);
		glVertex3f(xOutB, yBotB, zB);
		glVertex3f(xInB, yBotB, zB);

		glVertex3f(xInF, yTopF, zF);
		glVertex3f(xInF, yBotF, zF);
		glVertex3f(xInB, yBotB, zB);
		glVertex3f(xInB, yTopB, zB);

		glVertex3f(xInB, yTopB, zB);
		glVertex3f(xOutB, yTopB, zB);
		glVertex3f(xOutB, yBotB, zB);
		glVertex3f(xInB, yBotB, zB);

		glColor3f(0.58f, 0.60f, 0.63f);
		glVertex3f(xInF, yTopF, zF);
		glVertex3f(xOutF, yTopF, zF);
		glVertex3f(xOutRim, yTopRim, zF);
		glVertex3f(xInRim, yTopRim, zF);

		glVertex3f(xInF, yBotF, zF);
		glVertex3f(xOutF, yBotF, zF);
		glVertex3f(xOutRim, yBotRim, zF);
		glVertex3f(xInRim, yBotRim, zF);

		glVertex3f(xInF, yTopF, zF);
		glVertex3f(xInF, yBotF, zF);
		glVertex3f(xInRim, yBotRim, zF);
		glVertex3f(xInRim, yTopRim, zF);

		glVertex3f(xOutF, yTopF, zF);
		glVertex3f(xOutF, yBotF, zF);
		glVertex3f(xOutRim, yBotRim, zF);
		glVertex3f(xOutRim, yTopRim, zF);

		glColor3f(0.06f, 0.06f, 0.07f);
		glVertex3f(xInRim, yTopRim, zF);
		glVertex3f(xOutRim, yTopRim, zF);
		glVertex3f(xOutRim, yTopRim, zRecess);
		glVertex3f(xInRim, yTopRim, zRecess);

		glVertex3f(xInRim, yBotRim, zF);
		glVertex3f(xOutRim, yBotRim, zF);
		glVertex3f(xOutRim, yBotRim, zRecess);
		glVertex3f(xInRim, yBotRim, zRecess);

		glVertex3f(xInRim, yTopRim, zF);
		glVertex3f(xInRim, yBotRim, zF);
		glVertex3f(xInRim, yBotRim, zRecess);
		glVertex3f(xInRim, yTopRim, zRecess);

		glVertex3f(xOutRim, yTopRim, zF);
		glVertex3f(xOutRim, yBotRim, zF);
		glVertex3f(xOutRim, yBotRim, zRecess);
		glVertex3f(xOutRim, yTopRim, zRecess);

		glVertex3f(xInRim, yTopRim, zRecess);
		glVertex3f(xOutRim, yTopRim, zRecess);
		glVertex3f(xOutRim, yBotRim, zRecess);
		glVertex3f(xInRim, yBotRim, zRecess);
		glEnd();
	}

	// Compound Delta Wings
	glColor3f(0.55f, 0.57f, 0.60f);
	for(int side = -1; side <= 1; side += 2)
	{
		GLfloat s = (GLfloat)side;

		GLfloat rLE_x = s * 0.18f, rLE_yt = 0.060f, rLE_yb = 0.045f, rLE_z = -1.10f;
		GLfloat rMid_x = s * 0.18f, rMid_yt = 0.095f, rMid_yb = 0.005f, rMid_z = -2.35f;
		GLfloat rTE_x = s * 0.18f, rTE_yt = 0.058f, rTE_yb = 0.048f, rTE_z = -3.20f;

		GLfloat kLE_x = s * 0.42f, kLE_yt = 0.030f, kLE_yb = 0.020f, kLE_z = -1.85f;
		GLfloat kMid_x = s * 0.42f, kMid_yt = 0.055f, kMid_yb = -0.005f, kMid_z = -2.45f;
		GLfloat kTE_x = s * 0.42f, kTE_yt = 0.028f, kTE_yb = 0.020f, kTE_z = -3.20f;

		GLfloat tLE_x = s * 1.35f, tLE_yt = -0.082f, tLE_yb = -0.088f, tLE_z = -2.95f;
		GLfloat tTE_x = s * 1.35f, tTE_yt = -0.082f, tTE_yb = -0.088f, tTE_z = -3.22f;

		glBegin(GL_TRIANGLES);
		glVertex3f(rLE_x, rLE_yt, rLE_z); glVertex3f(kLE_x, kLE_yt, kLE_z); glVertex3f(kMid_x, kMid_yt, kMid_z);
		glVertex3f(rLE_x, rLE_yt, rLE_z); glVertex3f(kMid_x, kMid_yt, kMid_z); glVertex3f(rMid_x, rMid_yt, rMid_z);
		glVertex3f(rMid_x, rMid_yt, rMid_z); glVertex3f(kMid_x, kMid_yt, kMid_z); glVertex3f(kTE_x, kTE_yt, kTE_z);
		glVertex3f(rMid_x, rMid_yt, rMid_z); glVertex3f(kTE_x, kTE_yt, kTE_z); glVertex3f(rTE_x, rTE_yt, rTE_z);
		glVertex3f(kLE_x, kLE_yt, kLE_z); glVertex3f(tLE_x, tLE_yt, tLE_z); glVertex3f(tTE_x, tTE_yt, tTE_z);
		glVertex3f(kLE_x, kLE_yt, kLE_z); glVertex3f(tTE_x, tTE_yt, tTE_z); glVertex3f(kMid_x, kMid_yt, kMid_z);
		glVertex3f(kMid_x, kMid_yt, kMid_z); glVertex3f(tTE_x, tTE_yt, tTE_z); glVertex3f(kTE_x, kTE_yt, kTE_z);

		glVertex3f(rLE_x, rLE_yb, rLE_z); glVertex3f(kLE_x, kLE_yb, kLE_z); glVertex3f(kMid_x, kMid_yb, kMid_z);
		glVertex3f(rLE_x, rLE_yb, rLE_z); glVertex3f(kMid_x, kMid_yb, kMid_z); glVertex3f(rMid_x, rMid_yb, rMid_z);
		glVertex3f(rMid_x, rMid_yb, rMid_z); glVertex3f(kMid_x, kMid_yb, kMid_z); glVertex3f(kTE_x, kTE_yb, kTE_z);
		glVertex3f(rMid_x, rMid_yb, rMid_z); glVertex3f(kTE_x, kTE_yb, kTE_z); glVertex3f(rTE_x, rTE_yb, rTE_z);
		glVertex3f(kLE_x, kLE_yb, kLE_z); glVertex3f(tLE_x, tLE_yb, tLE_z); glVertex3f(tTE_x, tTE_yb, tTE_z);
		glVertex3f(kLE_x, kLE_yb, kLE_z); glVertex3f(tTE_x, tTE_yb, tTE_z); glVertex3f(kMid_x, kMid_yb, kMid_z);
		glVertex3f(kMid_x, kMid_yb, kMid_z); glVertex3f(tTE_x, tTE_yb, tTE_z); glVertex3f(kTE_x, kTE_yb, kTE_z);
		glEnd();

		glBegin(GL_QUADS);
		glVertex3f(rLE_x, rLE_yt, rLE_z); glVertex3f(kLE_x, kLE_yt, kLE_z); glVertex3f(kLE_x, kLE_yb, kLE_z); glVertex3f(rLE_x, rLE_yb, rLE_z);
		glVertex3f(kLE_x, kLE_yt, kLE_z); glVertex3f(tLE_x, tLE_yt, tLE_z); glVertex3f(tLE_x, tLE_yb, tLE_z); glVertex3f(kLE_x, kLE_yb, kLE_z);
		glVertex3f(tLE_x, tLE_yt, tLE_z); glVertex3f(tTE_x, tTE_yt, tTE_z); glVertex3f(tTE_x, tTE_yb, tTE_z); glVertex3f(tLE_x, tLE_yb, tLE_z);
		glVertex3f(tTE_x, tTE_yt, tTE_z); glVertex3f(kTE_x, kTE_yt, kTE_z); glVertex3f(kTE_x, kTE_yb, kTE_z); glVertex3f(tTE_x, tTE_yb, tTE_z);
		glVertex3f(kTE_x, kTE_yt, kTE_z); glVertex3f(rTE_x, rTE_yt, rTE_z); glVertex3f(rTE_x, rTE_yb, rTE_z); glVertex3f(kTE_x, kTE_yb, kTE_z);
		glEnd();

		if(side == -1)
			glColor3f(0.85f, 0.12f, 0.12f);
		else
			glColor3f(0.10f, 0.78f, 0.15f);
		glBegin(GL_QUADS);
		glVertex3f(tLE_x, tLE_yt + 0.002f, tLE_z);
		glVertex3f(tLE_x + s * 0.025f, tLE_yt, tLE_z - 0.05f);
		glVertex3f(tLE_x + s * 0.025f, tLE_yb, tLE_z - 0.05f);
		glVertex3f(tLE_x, tLE_yb - 0.002f, tLE_z);
		glEnd();
		glColor3f(0.55f, 0.57f, 0.60f);
	}

	// Rear Fuselage Fairings
	for(int side = -1; side <= 1; side += 2)
	{
		GLfloat s = (GLfloat)side;
		glColor3f(0.52f, 0.54f, 0.57f);
		glBegin(GL_QUADS);
		glVertex3f(s * 0.14f, 0.10f, -2.70f); glVertex3f(s * 0.21f, 0.06f, -2.95f); glVertex3f(s * 0.19f, 0.05f, -3.38f); glVertex3f(s * 0.14f, 0.08f, -3.38f);
		glVertex3f(s * 0.21f, 0.06f, -2.95f); glVertex3f(s * 0.21f, -0.04f, -2.95f); glVertex3f(s * 0.19f, -0.04f, -3.38f); glVertex3f(s * 0.19f, 0.05f, -3.38f);
		glVertex3f(s * 0.14f, 0.08f, -3.38f); glVertex3f(s * 0.19f, 0.05f, -3.38f); glVertex3f(s * 0.19f, -0.04f, -3.38f); glVertex3f(s * 0.14f, -0.04f, -3.38f);
		glEnd();
	}

	// Vertical Tail Fin (Stabilizer)
	{
		GLfloat fLE_x = 0.025f, fLE_y = 0.16f, fLE_z = -2.35f;
		GLfloat mLE_x = 0.028f, mLE_y = 0.24f, mLE_z = -2.65f;
		GLfloat tLE_x = 0.006f, tLE_y = 0.92f, tLE_z = -3.28f;
		GLfloat tTE_x = 0.004f, tTE_y = 0.92f, tTE_z = -3.52f;
		GLfloat bTE_x = 0.012f, bTE_y = 0.16f, bTE_z = -3.38f;
		GLfloat bMid_x = 0.020f, bMid_y = 0.16f, bMid_z = -2.85f;

		glColor3f(0.55f, 0.57f, 0.60f);
		glBegin(GL_TRIANGLES);
		glVertex3f(fLE_x, fLE_y, fLE_z); glVertex3f(mLE_x, mLE_y, mLE_z); glVertex3f(bMid_x, bMid_y, bMid_z);
		glVertex3f(mLE_x, mLE_y, mLE_z); glVertex3f(tLE_x, tLE_y, tLE_z); glVertex3f(bMid_x, bMid_y, bMid_z);
		glVertex3f(tLE_x, tLE_y, tLE_z); glVertex3f(tTE_x, tTE_y, tTE_z); glVertex3f(bTE_x, bTE_y, bTE_z);
		glVertex3f(tLE_x, tLE_y, tLE_z); glVertex3f(bTE_x, bTE_y, bTE_z); glVertex3f(bMid_x, bMid_y, bMid_z);

		glVertex3f(-fLE_x, fLE_y, fLE_z); glVertex3f(-mLE_x, mLE_y, mLE_z); glVertex3f(-bMid_x, bMid_y, bMid_z);
		glVertex3f(-mLE_x, mLE_y, mLE_z); glVertex3f(-tLE_x, tLE_y, tLE_z); glVertex3f(-bMid_x, bMid_y, bMid_z);
		glVertex3f(-tLE_x, tLE_y, tLE_z); glVertex3f(-tTE_x, tTE_y, tTE_z); glVertex3f(-bTE_x, bTE_y, bTE_z);
		glVertex3f(-tLE_x, tLE_y, tLE_z); glVertex3f(-bTE_x, bTE_y, bTE_z); glVertex3f(-bMid_x, bMid_y, bMid_z);
		glEnd();

		glBegin(GL_QUADS);
		glVertex3f(-fLE_x, fLE_y, fLE_z); glVertex3f(fLE_x, fLE_y, fLE_z); glVertex3f(mLE_x, mLE_y, mLE_z); glVertex3f(-mLE_x, mLE_y, mLE_z);
		glVertex3f(-mLE_x, mLE_y, mLE_z); glVertex3f(mLE_x, mLE_y, mLE_z); glVertex3f(tLE_x, tLE_y, tLE_z); glVertex3f(-tLE_x, tLE_y, tLE_z);
		glVertex3f(-tLE_x, tLE_y, tLE_z); glVertex3f(tLE_x, tLE_y, tLE_z); glVertex3f(tTE_x, tTE_y, tTE_z); glVertex3f(-tTE_x, tTE_y, tTE_z);
		glVertex3f(-tTE_x, tTE_y, tTE_z); glVertex3f(tTE_x, tTE_y, tTE_z); glVertex3f(bTE_x, bTE_y, bTE_z); glVertex3f(-bTE_x, bTE_y, bTE_z);
		glEnd();
	}

	// Jet Engine Exhaust Nozzle
	{
		GLfloat zNozzleStart = -3.38f;
		GLfloat zNozzleEnd = -3.65f;
		GLfloat rNozzleStart = 0.17f;
		GLfloat rNozzleEnd = 0.135f;
		GLfloat x1First, y1First, x2First, y2First;

		glColor3f(0.28f, 0.24f, 0.20f);
		glBegin(GL_TRIANGLE_STRIP);
		for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.1f)
		{
			GLfloat x1 = rNozzleStart * cosf(angle);
			GLfloat y1 = rNozzleStart * sinf(angle);
			GLfloat x2 = rNozzleEnd * cosf(angle);
			GLfloat y2 = rNozzleEnd * sinf(angle);

			if(angle == 0.0f)
			{
				x1First = x1;
				y1First = y1;
				x2First = x2;
				y2First = y2;
			}

			glVertex3f(x1, y1, zNozzleStart);
			glVertex3f(x2, y2, zNozzleEnd);
		}
		glVertex3f(x1First, y1First, zNozzleStart);
		glVertex3f(x2First, y2First, zNozzleEnd);
		glEnd();

		GLfloat zExhaustDisc = -3.55f;
		GLfloat rExhaustDisc = 0.125f;
		glColor3f(0.05f, 0.05f, 0.06f);
		glBegin(GL_TRIANGLE_FAN);
		glVertex3f(0.0f, 0.0f, zExhaustDisc);
		for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.1f)
		{
			GLfloat x = rExhaustDisc * cosf(angle);
			GLfloat y = rExhaustDisc * sinf(angle);
			if(angle == 0.0f)
			{
				x1First = x;
				y1First = y;
			}
			glVertex3f(x, y, zExhaustDisc);
		}
		glVertex3f(x1First, y1First, zExhaustDisc);
		glEnd();
	}

	// Underwing Pylons & Missiles
	{
		GLfloat xPylon[2] = { 0.62f, 1.12f };
		GLfloat yWingBot[2] = { 0.005f, -0.060f };
		GLfloat zPylonF[2] = { -2.40f, -2.75f };
		GLfloat zPylonB[2] = { -2.90f, -3.12f };
		GLfloat halfW = 0.010f;
		GLfloat pylonH = 0.075f;
		GLfloat rMissile = 0.022f;

		for(int side = -1; side <= 1; side += 2)
		{
			GLfloat s = (GLfloat)side;
			for(int p = 0; p < 2; p++)
			{
				GLfloat xM = s * xPylon[p];
				GLfloat yTop = yWingBot[p];
				GLfloat yBot = yTop - pylonH;
				GLfloat zPF = zPylonF[p];
				GLfloat zPB = zPylonB[p];

				glColor3f(0.45f, 0.47f, 0.50f);
				glBegin(GL_QUADS);
				glVertex3f(xM - halfW, yTop, zPF); glVertex3f(xM - halfW, yBot, zPF); glVertex3f(xM - halfW, yBot, zPB); glVertex3f(xM - halfW, yTop, zPB);
				glVertex3f(xM + halfW, yTop, zPF); glVertex3f(xM + halfW, yBot, zPF); glVertex3f(xM + halfW, yBot, zPB); glVertex3f(xM + halfW, yTop, zPB);
				glVertex3f(xM - halfW, yTop, zPF); glVertex3f(xM + halfW, yTop, zPF); glVertex3f(xM + halfW, yBot, zPF); glVertex3f(xM - halfW, yBot, zPF);
				glVertex3f(xM - halfW, yTop, zPB); glVertex3f(xM + halfW, yTop, zPB); glVertex3f(xM + halfW, yBot, zPB); glVertex3f(xM - halfW, yBot, zPB);
				glVertex3f(xM - halfW, yBot, zPF); glVertex3f(xM + halfW, yBot, zPF); glVertex3f(xM + halfW, yBot, zPB); glVertex3f(xM - halfW, yBot, zPB);
				glEnd();

				GLfloat yM = yBot - rMissile;
				GLfloat zMF = zPF + 0.10f;
				GLfloat zMB = zPB - 0.05f;
				GLfloat xFirst, yFirst;

				glColor3f(0.85f, 0.85f, 0.87f);
				glBegin(GL_TRIANGLE_STRIP);
				for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.3f)
				{
					GLfloat x = xM + rMissile * cosf(angle);
					GLfloat y = yM + rMissile * sinf(angle);
					if(angle == 0.0f)
					{
						xFirst = x;
						yFirst = y;
					}
					glVertex3f(x, y, zMF);
					glVertex3f(x, y, zMB);
				}
				glVertex3f(xFirst, yFirst, zMF);
				glVertex3f(xFirst, yFirst, zMB);
				glEnd();

				glColor3f(0.25f, 0.25f, 0.28f);
				glBegin(GL_TRIANGLE_FAN);
				glVertex3f(xM, yM, zMF + 0.09f);
				for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.3f)
				{
					GLfloat x = xM + rMissile * cosf(angle);
					GLfloat y = yM + rMissile * sinf(angle);
					if(angle == 0.0f)
					{
						xFirst = x;
						yFirst = y;
					}
					glVertex3f(x, y, zMF);
				}
				glVertex3f(xFirst, yFirst, zMF);
				glEnd();

				GLfloat finSpan = 0.045f;
				GLfloat zFinF = zMB + 0.09f;
				glBegin(GL_TRIANGLES);
				glVertex3f(xM, yM + rMissile, zFinF); glVertex3f(xM, yM + finSpan, zMB); glVertex3f(xM, yM, zMB);
				glVertex3f(xM, yM - rMissile, zFinF); glVertex3f(xM, yM - finSpan, zMB); glVertex3f(xM, yM, zMB);
				glVertex3f(xM + rMissile, yM, zFinF); glVertex3f(xM + finSpan, yM, zMB); glVertex3f(xM, yM, zMB);
				glVertex3f(xM - rMissile, yM, zFinF); glVertex3f(xM - finSpan, yM, zMB); glVertex3f(xM, yM, zMB);
				glEnd();
			}
		}
	}

	// Ventral Strake
	{
		glColor3f(0.48f, 0.50f, 0.53f);
		glBegin(GL_QUADS);
		glVertex3f(-0.008f, -0.21f, -1.15f); glVertex3f(0.008f, -0.21f, -1.15f); glVertex3f(0.008f, -0.27f, -1.35f); glVertex3f(-0.008f, -0.27f, -1.35f);
		glVertex3f(-0.008f, -0.27f, -1.35f); glVertex3f(0.008f, -0.27f, -1.35f); glVertex3f(0.008f, -0.21f, -1.45f); glVertex3f(-0.008f, -0.21f, -1.45f);
		glEnd();
	}

	// IAF Roundels & Flag Markings
	{
		GLfloat rWing[3] = { 0.13f, 0.085f, 0.042f };
		GLfloat rFuse[3] = { 0.065f, 0.043f, 0.022f };
		GLfloat colors[3][3] = {
			{ 1.0f, 0.60f, 0.20f },
			{ 1.0f, 1.0f, 1.0f },
			{ 0.07f, 0.53f, 0.03f }
		};

		for(int side = -1; side <= 1; side += 2)
		{
			GLfloat s = (GLfloat)side;
			GLfloat xW = s * 0.78f;
			GLfloat zW = -2.75f;

			for(int c = 0; c < 3; c++)
			{
				GLfloat xFirst, yFirst, zFirst;
				GLfloat yOffset = 0.005f + 0.001f * c;
				glColor3f(colors[c][0], colors[c][1], colors[c][2]);
				glBegin(GL_TRIANGLE_FAN);
				GLfloat yC = 0.035f - 0.115f * ((fabsf(xW) - 0.42f) / (1.35f - 0.42f)) + yOffset;
				glVertex3f(xW, yC, zW);
				for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.2f)
				{
					GLfloat x = xW + rWing[c] * cosf(angle);
					GLfloat z = zW + rWing[c] * sinf(angle);
					GLfloat y = 0.035f - 0.115f * ((fabsf(x) - 0.42f) / (1.35f - 0.42f)) + yOffset;
					if(angle == 0.0f)
					{
						xFirst = x;
						yFirst = y;
						zFirst = z;
					}
					glVertex3f(x, y, z);
				}
				glVertex3f(xFirst, yFirst, zFirst);
				glEnd();
			}

			GLfloat zF = -0.78f;
			GLfloat yF = 0.02f;
			for(int c = 0; c < 3; c++)
			{
				GLfloat yFirst, zFirst;
				GLfloat xF = s * (0.21f + 0.005f + 0.001f * c);
				glColor3f(colors[c][0], colors[c][1], colors[c][2]);
				glBegin(GL_TRIANGLE_FAN);
				glVertex3f(xF, yF, zF);
				for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.2f)
				{
					GLfloat y = yF + rFuse[c] * cosf(angle);
					GLfloat z = zF + rFuse[c] * sinf(angle);
					if(angle == 0.0f)
					{
						yFirst = y;
						zFirst = z;
					}
					glVertex3f(xF, y, z);
				}
				glVertex3f(xF, yFirst, zFirst);
				glEnd();
			}

			GLfloat xFlag = s * (0.018f + 0.005f);
			GLfloat zFlag1 = -3.08f;
			GLfloat zFlag2 = -3.17f;
			GLfloat zFlag3 = -3.26f;
			GLfloat zFlag4 = -3.35f;
			glBegin(GL_QUADS);
			glColor3f(colors[0][0], colors[0][1], colors[0][2]);
			glVertex3f(xFlag, 0.65f, zFlag1); glVertex3f(xFlag, 0.65f, zFlag2); glVertex3f(xFlag, 0.52f, zFlag2); glVertex3f(xFlag, 0.52f, zFlag1);
			glColor3f(colors[1][0], colors[1][1], colors[1][2]);
			glVertex3f(xFlag, 0.65f, zFlag2); glVertex3f(xFlag, 0.65f, zFlag3); glVertex3f(xFlag, 0.52f, zFlag3); glVertex3f(xFlag, 0.52f, zFlag2);
			glColor3f(colors[2][0], colors[2][1], colors[2][2]);
			glVertex3f(xFlag, 0.65f, zFlag3); glVertex3f(xFlag, 0.65f, zFlag4); glVertex3f(xFlag, 0.52f, zFlag4); glVertex3f(xFlag, 0.52f, zFlag3);
			glEnd();
		}
	}

}

void drawPlaneFlame(GLfloat r, GLfloat g, GLfloat b)
{
	GLfloat zBase = -3.62f;
	GLfloat zTip = -4.60f;
	GLfloat rFlame = 0.11f;
	GLfloat xFirst, yFirst;

	glColor3f(r, g, b);
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(0.0f, 0.0f, zTip);
	for(GLfloat angle = 0.0f; angle <= 2.0f * M_PI; angle = angle + 0.2f)
	{
		GLfloat x = rFlame * cosf(angle);
		GLfloat y = rFlame * sinf(angle);
		if(angle == 0.0f)
		{
			xFirst = x;
			yFirst = y;
		}
		glVertex3f(x, y, zBase);
	}
	glVertex3f(xFirst, yFirst, zBase);
	glEnd();
}

void drawTejasPlane(GLfloat flameR, GLfloat flameG, GLfloat flameB)
{
	glScalef(0.08f, 0.08f, 0.08f);
	glTranslatef(0.0f, 0.0f, 1.50f);
	drawFighterJetTejasMK2();
	drawPlaneFlame(flameR, flameG, flameB);
}

void Render()
{
	// code
	// fprintf(gpFile, "PPP:Render() function called... \n");
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Actual Color is given by this call, GL_COLOR_BUFFER_BIT -> every bit
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	
	glPushMatrix();
	glScalef(0.88f, 0.88f, 0.88f);
	glRotatef(-45.0f, 0.0f, 1.0f, 0.0f);
	glRotatef(-10.0f, 1.0f, 0.0f, 0.0f);
	drawBharat(-0.905f, -0.20f);
	glPopMatrix();

	if(ppp_selectedLetterForMovement == '\0' && gPlanePhase >= 1 && gPlanePhase <= 3)
	{
		GLfloat xMerge = -0.50f;
		GLfloat xSplit = 0.50f;
		GLfloat yMid = -0.02f;
		GLfloat yGap = 0.08f;
		GLfloat zPlane = -0.80f;
		GLfloat Rx = 0.55f;
		GLfloat Ry = 1.10f;
		GLfloat rad = gPlaneOrbitAngle * ((GLfloat)M_PI / 180.0f);

		// Middle Plane
		glPushMatrix();
		glTranslatef(gPlaneMidX, yMid, zPlane);
		glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(gMidPlaneSpinZ, 0.0f, 0.0f, 1.0f);
		drawTejasPlane(1.0f, 1.0f, 1.0f);
		glPopMatrix();

		// Top Plane
		glPushMatrix();
		if(gPlanePhase == 1)
		{
			GLfloat px = xMerge - Rx * sinf(rad);
			GLfloat py = (yMid + yGap) + Ry * (1.0f - cosf(rad));
			GLfloat pitch = -atan2f(Ry * sinf(rad), Rx * cosf(rad) + 0.0001f) * (180.0f / (GLfloat)M_PI);
			glTranslatef(px, py, zPlane);
			glRotatef(pitch, 0.0f, 0.0f, 1.0f);
		}
		else if(gPlanePhase == 2)
		{
			glTranslatef(gPlaneMidX, yMid + yGap, zPlane);
		}
		else
		{
			GLfloat px = xSplit + Rx * sinf(rad);
			GLfloat py = (yMid + yGap) + Ry * (1.0f - cosf(rad));
			GLfloat pitch = atan2f(Ry * sinf(rad), Rx * cosf(rad) + 0.0001f) * (180.0f / (GLfloat)M_PI);
			glTranslatef(px, py, zPlane);
			glRotatef(pitch, 0.0f, 0.0f, 1.0f);
		}
		glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(gPlaneSpinX, 0.0f, 0.0f, 1.0f);
		drawTejasPlane(1.0f, 0.55f, 0.0f);
		glPopMatrix();

		// Bottom Plane
		glPushMatrix();
		if(gPlanePhase == 1)
		{
			GLfloat px = xMerge - Rx * sinf(rad);
			GLfloat py = (yMid - yGap) - Ry * (1.0f - cosf(rad));
			GLfloat pitch = atan2f(Ry * sinf(rad), Rx * cosf(rad) + 0.0001f) * (180.0f / (GLfloat)M_PI);
			glTranslatef(px, py, zPlane);
			glRotatef(pitch, 0.0f, 0.0f, 1.0f);
		}
		else if(gPlanePhase == 2)
		{
			glTranslatef(gPlaneMidX, yMid - yGap, zPlane);
		}
		else
		{
			GLfloat px = xSplit + Rx * sinf(rad);
			GLfloat py = (yMid - yGap) - Ry * (1.0f - cosf(rad));
			GLfloat pitch = -atan2f(Ry * sinf(rad), Rx * cosf(rad) + 0.0001f) * (180.0f / (GLfloat)M_PI);
			glTranslatef(px, py, zPlane);
			glRotatef(pitch, 0.0f, 0.0f, 1.0f);
		}
		glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
		glRotatef(gPlaneSpinX, 0.0f, 0.0f, 1.0f);
		drawTejasPlane(0.07f, 0.75f, 0.05f);
		glPopMatrix();
	}
	
	// 2 Double Buffring
	SwapBuffers(ghdc);
}

void Update()
{
	float charSpacing = 0.070f;

	// code
	if(ppp_selectedLetterForMovement == 'B')
	{
		ppp_lettersMovemetPointX += 0.0005;
		if(ppp_lettersMovemetPointX > (EPSILON + gPointX)){
			ppp_selectedLetterForMovement = 'H';
			ppp_lettersMovemetPointX = -1.50f;
			ppp_lettersMovemetPointY = 1.20f;
			gPointX += 0.24f + charSpacing;
		}
	}

	if(ppp_selectedLetterForMovement == 'H')
	{
		float targetX = gPointX;
        float targetY = gPointY;
		float dx = targetX - (-1.50f); // total X distance (0.905)
        float dy = targetY - (1.20f);  // total Y distance (-1.40)
		float slope = dy / dx;
		
		float xInc = 0.0005;
		float yInc = slope * xInc;
		ppp_lettersMovemetPointX += xInc;
		ppp_lettersMovemetPointY += yInc;
		if(ppp_lettersMovemetPointX > (EPSILON + gPointX)){
			ppp_selectedLetterForMovement = 'A';
			ppp_lettersMovemetPointX = -1.50f;
			ppp_lettersMovemetPointY = -1.20f;
			gPointX += 0.24f + charSpacing;
		}
	}

	if(ppp_selectedLetterForMovement == 'A')
	{
		float targetX = gPointX;
        float targetY = gPointY;
		float dx = targetX - (-1.50f); // total X distance (0.905)
        float dy = targetY - (-1.20f);  // total Y distance (-1.40)
		float slope = dy / dx;
		
		float xInc = 0.0005;
		float yInc = slope * xInc;
		ppp_lettersMovemetPointX += xInc;
		ppp_lettersMovemetPointY += yInc;
		if(ppp_lettersMovemetPointX > (EPSILON + gPointX)){
			ppp_selectedLetterForMovement = 'R';
			ppp_lettersMovemetPointX = 1.50f;
			ppp_lettersMovemetPointY = 1.20f;
			gPointX += 0.25f + charSpacing;
		}
	}

	if(ppp_selectedLetterForMovement == 'R')
	{
		float targetX = gPointX;
        float targetY = gPointY;
		float dx = -targetX + (1.50f); // total X distance (0.905)
        float dy = -targetY + (1.20f);  // total Y distance (-1.40)
		float slope = dy / dx;
		
		float xInc = 0.0005;
		float yInc = slope * xInc;
		ppp_lettersMovemetPointX -= xInc;
		ppp_lettersMovemetPointY -= yInc;
		if(ppp_lettersMovemetPointX < (EPSILON + gPointX)){
			ppp_selectedLetterForMovement = 'Z';
			ppp_lettersMovemetPointX = 1.50f;
			ppp_lettersMovemetPointY = -1.20f;
			gPointX += 0.24f + charSpacing;
		}
	}

	if(ppp_selectedLetterForMovement == 'Z')
	{
		float targetX = gPointX;
        float targetY = gPointY;
		float dx = -targetX + (1.50f); // total X distance (0.905)
        float dy = targetY - (-1.20f);  // total Y distance (-1.40)
		float slope = dy / dx;
		
		float xInc = 0.0005;
		float yInc = slope * xInc;
		ppp_lettersMovemetPointX -= xInc;
		ppp_lettersMovemetPointY += yInc;
		if(ppp_lettersMovemetPointX < (EPSILON + gPointX)){
			ppp_selectedLetterForMovement = 'T';
			ppp_lettersMovemetPointX = 1.50f;
			ppp_lettersMovemetPointY = gPointY;
			gPointX += 0.25f + charSpacing;
		}
	}

	if(ppp_selectedLetterForMovement == 'T')
	{
		ppp_lettersMovemetPointX -= 0.0005;
		if(ppp_lettersMovemetPointX < (EPSILON + gPointX)){
			ppp_selectedLetterForMovement = '\0';
			ppp_lettersMovemetPointX = 0.0f;
			ppp_lettersMovemetPointY = 0.0f;
			gPlanePhase = 1;
			gPlaneOrbitAngle = 90.0f;
			gPlaneMidX = -1.45f;
			gPlaneSpinX = 0.0f;
			gMidPlaneSpinZ = 0.0f;
		}
	}

	if(ppp_selectedLetterForMovement == '\0')
	{
		GLfloat xMerge = -0.50f;
		GLfloat xSplit = 0.50f;
		GLfloat letterCenterX[6] = { -0.488f, -0.295f, -0.100f, 0.096f, 0.292f, 0.491f };

		if(gPlanePhase == 1)
		{
			gPlaneOrbitAngle -= 0.04f;
			gPlaneMidX = xMerge - 0.95f * (gPlaneOrbitAngle / 90.0f);
			if(gPlaneOrbitAngle <= 65.0f && gPlaneOrbitAngle >= 25.0f)
				gPlaneSpinX = ((65.0f - gPlaneOrbitAngle) / 40.0f) * 360.0f;
			else
				gPlaneSpinX = 0.0f;

			if(gPlaneOrbitAngle <= 0.0f)
			{
				gPlaneOrbitAngle = 0.0f;
				gPlaneMidX = xMerge;
				gPlaneSpinX = 0.0f;
				gPlanePhase = 2;
			}
		}
		else if(gPlanePhase == 2)
		{
			gPlaneMidX += 0.0006f;
			if(gPlaneMidX >= -0.25f && gPlaneMidX <= 0.25f)
				gMidPlaneSpinZ = ((gPlaneMidX + 0.25f) / 0.50f) * 360.0f;
			else
				gMidPlaneSpinZ = 0.0f;

			if(gPlaneMidX >= xSplit)
			{
				gPlaneMidX = xSplit;
				gPlaneOrbitAngle = 0.0f;
				gMidPlaneSpinZ = 0.0f;
				gPlanePhase = 3;
			}
		}
		else if(gPlanePhase == 3)
		{
			gPlaneOrbitAngle += 0.04f;
			gPlaneMidX = xSplit + 0.95f * (gPlaneOrbitAngle / 90.0f);
			if(gPlaneOrbitAngle >= 25.0f && gPlaneOrbitAngle <= 65.0f)
				gPlaneSpinX = ((gPlaneOrbitAngle - 25.0f) / 40.0f) * 360.0f;
			else
				gPlaneSpinX = 0.0f;

			if(gPlaneOrbitAngle >= 90.0f)
			{
				gPlaneOrbitAngle = 90.0f;
				gPlaneSpinX = 0.0f;
				gPlanePhase = 4;
			}
		}

		if(gPlanePhase >= 2)
		{
			for(int i = 0; i < 6; i++)
			{
				if(gPlaneMidX >= letterCenterX[i] && gLetterAlpha[i] < 1.0f)
				{
					gLetterAlpha[i] += 0.003f;
					if(gLetterAlpha[i] > 1.0f)
						gLetterAlpha[i] = 1.0f;
				}
			}
		}
	}

	// fprintf(gpFile, "PPP:Update() function called... \n");
}

void Uninitialize()
{
	// code
	fprintf(gpFile, "PPP:Uninitialize() function called... \n");
	// stop sound
	PlaySound(NULL, NULL, 0);
	// if exiting in full screen first restore and then processed
	if(bFullScreen == TRUE)
	{
		ToggleFullScreen();
	}

	// first check the current context and if it is then unmake it
	if(wglGetCurrentContext() == ghrc)
	{
		wglMakeCurrent(NULL, NULL); // unmake
	}

	// now destroy the current rendering context
	if(ghrc)
	{
		wglDeleteContext(ghrc);
		ghrc = NULL;
	}
	
	// release the device context
	if(ghdc)
	{
		ReleaseDC(ghwnd, ghdc);
		ghdc = NULL;
	}

	if(ghwnd)
	{
		DestroyWindow(ghwnd);
		ghwnd = NULL;
	}

	// Close Log File
        if(gpFile)
        {
                fprintf(gpFile, "PPP: Program Terminated Successfully...\n");
                fclose(gpFile);
                gpFile = NULL;
        }
}
