#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
HWND text1,text2,text3,botton1,botton2,botton3,botton4;
HBRUSH hBrush;
/* This is where all the input to the window goes to */
LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam) {
	switch(Message) {
		/* Upon destruction, tell the main thread to stop */
		case WM_CREATE:
		text1 = CreateWindow("Static" , "   Please input two numbers" , WS_VISIBLE | WS_CHILD | WS_BORDER ,20,10,200,25,hwnd,NULL,NULL,NULL);
		text2 = CreateWindowA("EDIT","",WS_VISIBLE | WS_CHILD | WS_BORDER | WS_TABSTOP | ES_LEFT,40,45,160,25,hwnd,(HMENU)5,NULL,NULL);
		text3 = CreateWindowA("EDIT","",WS_VISIBLE | WS_CHILD | WS_BORDER | WS_TABSTOP | ES_LEFT,40,80,160,25,hwnd,(HMENU)6,NULL,NULL);
		botton1 = CreateWindow("BUTTON","+" , WS_VISIBLE | WS_CHILD ,40,120,30,20,hwnd,(HMENU) 1,NULL,NULL);
		botton2 = CreateWindow("BUTTON","-" , WS_VISIBLE | WS_CHILD ,83,120,30,20,hwnd,(HMENU) 2,NULL,NULL);
		botton3 = CreateWindow("BUTTON","*" , WS_VISIBLE | WS_CHILD ,126,120,30,20,hwnd,(HMENU) 3,NULL,NULL);
		botton4 = CreateWindow("BUTTON","/" , WS_VISIBLE | WS_CHILD ,170,120,30,20,hwnd,(HMENU) 4,NULL,NULL);
		SetFocus(text2);
		break;


		case WM_COMMAND:
		{
			int id = LOWORD(wParam);
		if (id < 1 || id > 4) break;
		if (GetWindowTextLengthA(text2) == 0 || GetWindowTextLengthA(text3) == 0) {
        MessageBoxA(hwnd, "Please input both numbers.", "Result", MB_OK);
        break;
        }
    	char t[100];
    	double a,b,ans=0;
    	GetWindowText(text2, t, 100);
    	a = atof(t);
    	GetWindowText(text3, t, 100);
    	b = atof(t);

    switch(LOWORD(wParam))
    {
        case 1:
            ans = a + b;
            break;
        case 2:
            ans = a - b;
            break;
        case 3:
            ans = a * b;
            break;
        case 4:
			if (b == 0) {
        	MessageBox(hwnd,"Divide by zero!","Result",MB_OK);
        	break;
    		}
            ans = a / b;
            break;
    }

    sprintf(t,"%f",ans);
    MessageBox(hwnd,t,"Result",MB_OK);
	break;
	}

		case WM_DESTROY: {
			DeleteObject(hBrush);
			PostQuitMessage(0);
			break;
		}
		
		/* All other messages (a lot of them) are processed using default procedures */
		default:
			return DefWindowProc(hwnd, Message, wParam, lParam);
	}
	return 0;
}

/* The 'main' function of Win32 GUI programs: this is where execution starts */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	WNDCLASSEX wc; /* A properties struct of our window */
	HWND hwnd; /* A 'HANDLE', hence the H, or a pointer to our window */
	MSG msg; /* A temporary location for all messages */

	/* zero out the struct and set the stuff we want to modify */
	memset(&wc,0,sizeof(wc));
	wc.cbSize	 = sizeof(WNDCLASSEX);
	wc.lpfnWndProc	 = WndProc; /* This is where we will send messages to */
	wc.hInstance	 = hInstance;
	wc.hCursor	 = LoadCursor(NULL, IDC_ARROW);
	
	/* White, COLOR_WINDOW is just a #define for a system color, try Ctrl+Clicking it */
	hBrush = CreateSolidBrush(RGB(0,150,255)); 
	wc.hbrBackground = hBrush;
	wc.lpszClassName = "WindowClass";
	wc.hIcon	 = LoadIcon(NULL, IDI_APPLICATION); /* Load a standard icon */
	wc.hIconSm	 = LoadIcon(NULL, IDI_APPLICATION); /* use the name "A" to use the project icon */

	if(!RegisterClassEx(&wc)) {
		MessageBox(NULL, "Window Registration Failed!","Error!",MB_ICONEXCLAMATION|MB_OK);
		return 0;
	}

	hwnd = CreateWindowEx(WS_EX_CLIENTEDGE,"WindowClass","My Calculator",WS_VISIBLE|WS_SYSMENU,
		CW_USEDEFAULT, /* x */
		CW_USEDEFAULT, /* y */
		250, /* width */
		200, /* height */
		NULL,NULL,hInstance,NULL);

	if(hwnd == NULL) {
		MessageBox(NULL, "Window Creation Failed!","Error!",MB_ICONEXCLAMATION|MB_OK);
		return 0;
	}

	/*
		This is the heart of our program where all input is processed and 
		sent to WndProc. Note that GetMessage blocks code flow until it receives something, so
		this loop will not produce unreasonably high CPU usage
	*/
	while(GetMessage(&msg, NULL, 0, 0) > 0) { /* If no error is received... */
		TranslateMessage(&msg); /* Translate key codes to chars if present */
		DispatchMessage(&msg); /* Send it to WndProc */
	}
	return msg.wParam;
}
