#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <string.h>

//------------DE AQUI HASTA LA LINEA 257 TERMINA EL CODIGO DE BLOQUEO DE TECLADO-----------

HHOOK ganchoGlobalTeclado = NULL;
HANDLE hiloVigilanteTeclado = NULL;
DWORD identificadorHiloTeclado = 0;
HANDLE eventoHookListo = NULL;

volatile BOOL winIzquierdaPresionada = FALSE;
volatile BOOL winDerechaPresionada = FALSE;
volatile BOOL salidaEmergenciaSolicitada = FALSE;
DWORD errorInstalacionHook = ERROR_SUCCESS;

void desactivarEscudoTeclado(void);

void enviarKeyUpLimpio(BYTE vk) {
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vk;
    input.ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(1, &input, sizeof(INPUT));
}

void forzarLiberacionDeTeclas(void) {
    /* Solo llamar cuando el hook NO este activo para no re-disparar el hook */
    enviarKeyUpLimpio(VK_LWIN);
    enviarKeyUpLimpio(VK_RWIN);
    enviarKeyUpLimpio(VK_CONTROL);
    enviarKeyUpLimpio(VK_LCONTROL);
    enviarKeyUpLimpio(VK_RCONTROL);
    enviarKeyUpLimpio(VK_MENU);
    enviarKeyUpLimpio(VK_LMENU);
    enviarKeyUpLimpio(VK_RMENU);
    enviarKeyUpLimpio(VK_SHIFT);
    enviarKeyUpLimpio(VK_LSHIFT);
    enviarKeyUpLimpio(VK_RSHIFT);
    winIzquierdaPresionada = FALSE;
    winDerechaPresionada = FALSE;
}

BOOL esTeclaPermitida(DWORD codigoTecla) {
    if (codigoTecla >= 0x30 && codigoTecla <= 0x39) return TRUE; /* 0-9 */
    if (codigoTecla >= 0x41 && codigoTecla <= 0x5A) return TRUE; /* A-Z */
    if (codigoTecla >= VK_NUMPAD0 && codigoTecla <= VK_DIVIDE) return TRUE;
    if (codigoTecla >= 0xBA && codigoTecla <= 0xC0) return TRUE;
    if (codigoTecla >= 0xDB && codigoTecla <= 0xDF) return TRUE;
    if (codigoTecla == 0xE2) return TRUE;
    if (codigoTecla == VK_SPACE || codigoTecla == VK_RETURN || codigoTecla == VK_BACK) return TRUE;
    if (codigoTecla == VK_SHIFT || codigoTecla == VK_LSHIFT || codigoTecla == VK_RSHIFT || codigoTecla == VK_CAPITAL) return TRUE;
    return FALSE;
}

LRESULT CALLBACK interceptorDeTeclado(int codigoAccion, WPARAM tipoMensaje, LPARAM datosTecla) {
    if (codigoAccion == HC_ACTION) {
        PKBDLLHOOKSTRUCT infoTeclado = (PKBDLLHOOKSTRUCT)datosTecla;
        DWORD codigoTecla = infoTeclado->vkCode;

        BOOL esPulsacion = (tipoMensaje == WM_KEYDOWN || tipoMensaje == WM_SYSKEYDOWN);
        BOOL esSoltar    = (tipoMensaje == WM_KEYUP    || tipoMensaje == WM_SYSKEYUP);

        BOOL ctrlActivo  = ((GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0) ||
                           ((GetAsyncKeyState(VK_LCONTROL) & 0x8000) != 0) ||
                           ((GetAsyncKeyState(VK_RCONTROL) & 0x8000) != 0);
        BOOL shiftActivo = ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0) ||
                           ((GetAsyncKeyState(VK_LSHIFT) & 0x8000) != 0) ||
                           ((GetAsyncKeyState(VK_RSHIFT) & 0x8000) != 0);
        BOOL altActivo   = ((infoTeclado->flags & LLKHF_ALTDOWN) != 0) ||
                           ((GetAsyncKeyState(VK_MENU) & 0x8000) != 0);

        /* Escape de emergencia para no quedar atrapado en pruebas: Ctrl + Shift + Q */
        if (esPulsacion && ctrlActivo && shiftActivo && codigoTecla == 'Q') {
            salidaEmergenciaSolicitada = TRUE;
            if (identificadorHiloTeclado != 0) {
                PostThreadMessage(identificadorHiloTeclado, WM_QUIT, 0, 0);
            }
            return 1;
        }

        /* Rastreo de teclas Windows */
        if (codigoTecla == VK_LWIN) {
            if (esPulsacion) {
                winIzquierdaPresionada = TRUE;
                return 1; /* Bloquea abrir menu Inicio al pulsar Win */
            }
            if (esSoltar) {
                winIzquierdaPresionada = FALSE;
                /* Dejamos pasar el KEYUP para que el estado de la tecla no quede colgado */
                return CallNextHookEx(ganchoGlobalTeclado, codigoAccion, tipoMensaje, datosTecla);
            }
        } else if (codigoTecla == VK_RWIN) {
            if (esPulsacion) {
                winDerechaPresionada = TRUE;
                return 1;
            }
            if (esSoltar) {
                winDerechaPresionada = FALSE;
                /* Dejamos pasar el KEYUP para que el estado de la tecla no quede colgado */
                return CallNextHookEx(ganchoGlobalTeclado, codigoAccion, tipoMensaje, datosTecla);
            }
        }

        BOOL winActivaAhora = winIzquierdaPresionada ||
                              winDerechaPresionada ||
                              ((GetAsyncKeyState(VK_LWIN) & 0x8000) != 0) ||
                              ((GetAsyncKeyState(VK_RWIN) & 0x8000) != 0);

        /* Bloquear cualquier combinacion con Windows (Win+G, Win+1..9, Win+P, Win+D, etc.) */
        if (winActivaAhora) {
            return 1;
        }

        if (esPulsacion) {
            if (codigoTecla == VK_APPS) return 1;
            if (codigoTecla >= VK_F1 && codigoTecla <= VK_F24) return 1;
            if (codigoTecla == VK_ESCAPE || codigoTecla == VK_DELETE || codigoTecla == VK_INSERT ||
                codigoTecla == VK_SNAPSHOT || codigoTecla == VK_PAUSE) return 1;
            if (codigoTecla == VK_CONTROL || codigoTecla == VK_LCONTROL || codigoTecla == VK_RCONTROL ||
                codigoTecla == VK_MENU    || codigoTecla == VK_LMENU    || codigoTecla == VK_RMENU) return 1;

            if (ctrlActivo || altActivo) return 1;
            if (!esTeclaPermitida(codigoTecla)) return 1;
        }
    }
    return CallNextHookEx(ganchoGlobalTeclado, codigoAccion, tipoMensaje, datosTecla);
}

DWORD WINAPI ejecutarCicloVigilante(PVOID parametroOpcional) {
    (void)parametroOpcional;
    MSG mensajeInicial;
    PeekMessage(&mensajeInicial, NULL, WM_USER, WM_USER, PM_NOREMOVE);

    ganchoGlobalTeclado = SetWindowsHookEx(WH_KEYBOARD_LL, interceptorDeTeclado, GetModuleHandle(NULL), 0);
    if (ganchoGlobalTeclado == NULL) {
        errorInstalacionHook = GetLastError();
        SetEvent(eventoHookListo);
        forzarLiberacionDeTeclas();
        return 1;
    }

    if (eventoHookListo != NULL) {
        SetEvent(eventoHookListo);
    }

    MSG mensajeWindows;
    while (GetMessage(&mensajeWindows, NULL, 0, 0) > 0) {
        TranslateMessage(&mensajeWindows);
        DispatchMessage(&mensajeWindows);
    }

    /* Desenganchar SIEMPRE en el mismo hilo que instalo el hook */
    if (ganchoGlobalTeclado != NULL) {
        UnhookWindowsHookEx(ganchoGlobalTeclado);
        ganchoGlobalTeclado = NULL;
    }

    /* Liberar cualquier tecla modificadora que haya quedado marcada */
    forzarLiberacionDeTeclas();
    return 0;
}

BOOL activarEscudoTeclado(void) {
    if (hiloVigilanteTeclado != NULL) {
        return ganchoGlobalTeclado != NULL;
    }

    salidaEmergenciaSolicitada = FALSE;
    errorInstalacionHook = ERROR_SUCCESS;
    eventoHookListo = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (eventoHookListo == NULL) {
        DWORD error = GetLastError();
        fprintf(stderr, "No se pudo crear el evento del hook (error %lu).\n", error);
        return FALSE;
    }

    hiloVigilanteTeclado = CreateThread(NULL, 0, ejecutarCicloVigilante, NULL, 0, &identificadorHiloTeclado);
    if (hiloVigilanteTeclado == NULL) {
        DWORD error = GetLastError();
        CloseHandle(eventoHookListo);
        eventoHookListo = NULL;
        fprintf(stderr, "No se pudo crear el hilo del hook (error %lu).\n", error);
        return FALSE;
    }

    DWORD resultadoEspera = WaitForSingleObject(eventoHookListo, INFINITE);
    CloseHandle(eventoHookListo);
    eventoHookListo = NULL;
    if (resultadoEspera != WAIT_OBJECT_0) {
        DWORD error = GetLastError();
        desactivarEscudoTeclado();
        fprintf(stderr, "No se pudo confirmar la instalacion del hook (error %lu).\n", error);
        return FALSE;
    }

    if (ganchoGlobalTeclado == NULL) {
        DWORD error = errorInstalacionHook;
        WaitForSingleObject(hiloVigilanteTeclado, INFINITE);
        CloseHandle(hiloVigilanteTeclado);
        hiloVigilanteTeclado = NULL;
        identificadorHiloTeclado = 0;
        fprintf(stderr, "No se pudo instalar el hook de teclado (error %lu).\n", error);
        return FALSE;
    }

    return TRUE;
}

void desactivarEscudoTeclado(void) {
    if (hiloVigilanteTeclado != NULL) {
        PostThreadMessage(identificadorHiloTeclado, WM_QUIT, 0, 0);
        WaitForSingleObject(hiloVigilanteTeclado, 1500);
        CloseHandle(hiloVigilanteTeclado);
        hiloVigilanteTeclado = NULL;
    }
    forzarLiberacionDeTeclas();
}

void bloquearBotonCerrarVentana(void) {
    HWND ventanaConsola = GetConsoleWindow();
    if (ventanaConsola != NULL) {
        HMENU menuSistema = GetSystemMenu(ventanaConsola, FALSE);
        if (menuSistema != NULL) {
            DeleteMenu(menuSistema, SC_CLOSE, MF_BYCOMMAND);
        }
    }
}

BOOL WINAPI interceptorSenalesConsola(DWORD tipoSenal) {
    if (tipoSenal == CTRL_C_EVENT || tipoSenal == CTRL_BREAK_EVENT) return TRUE;
    if (tipoSenal == CTRL_CLOSE_EVENT || tipoSenal == CTRL_LOGOFF_EVENT || tipoSenal == CTRL_SHUTDOWN_EVENT) {
        desactivarEscudoTeclado();
        return TRUE;
    }
    return FALSE;
}

LONG WINAPI manejadorExcepcionesCriticas(PVOID informacionExcepcion) {
    (void)informacionExcepcion;
    desactivarEscudoTeclado();
    return EXCEPTION_EXECUTE_HANDLER;
}

BOOL inicializarBlindajeTotal(void) {
    atexit(desactivarEscudoTeclado);
    SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)manejadorExcepcionesCriticas);
    bloquearBotonCerrarVentana();
    SetConsoleCtrlHandler(interceptorSenalesConsola, TRUE);
    return activarEscudoTeclado();
}

void finalizarBlindajeTotal(void) {
    desactivarEscudoTeclado();
}
//------------------------FIN DEL CODIGO DE BLOQUEO DE TECLADO------------//

void leer_un_caracter(char *destino) {
    *destino = (char)_getch();
}

//---------------------- FUNCION PRINCIPAL ----------------------//

int main(void) {

    char opcion;

    if (!inicializarBlindajeTotal()) {  //AQUI SE BLOQUEA EL TECLADO
        return EXIT_FAILURE;
    }

for(int i = 0; i < 10; i++) {

    printf("Ingrese una opcion (a, b, c): ");
    leer_un_caracter(&opcion);

    printf("La opcion ingresada es: %c\n", opcion);
}

    finalizarBlindajeTotal(); //AQUI SE DESBLOQUEA EL TECLADO
    return 0;
}
