#include <iostream>
#include <windows.h>
#include <atomic>
#include <thread>

//variables a changement d'etat
std::atomic<bool> start(false);
std::atomic<float> delay_ms(1);

//simulation du click gauche
void autoclick() {
    while (true) {
        if (start) {
            POINT cursorPos;
            GetCursorPos(&cursorPos);
            mouse_event(MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP, cursorPos.x, cursorPos.y, 0, 0);
            Sleep(delay_ms.load()); //temps de repos en ms
        } else Sleep(10); //pour pas bouffer du cpu
    }
}

//boucle principale
int main() {
    std::cout << "autoclicker: version=> 1.4" << std::endl;

    float t = 0; //espace entre 2 clicks
    std::thread(autoclick).detach(); //cree un thread en utilisant t

    //instruction
    std::cout << "press Alt to activate/desactivate the autoclick and Alt-GR to change the delay" << std::endl;
    //marquage 'delay' pour goto
    delay:
    std::cout << "delay between clicks(ms) >";
    std::cin >> t;
    delay_ms = t;

    while (true) {

        //opérateur de lancement
        if (GetAsyncKeyState(VK_LMENU) & 0x8000) {
            start = !start; //lancement de l'autoclick
            std::cout << (start ? "Autoclick activated." : "Autoclick desactivated.") << std::endl;
            Sleep(300); //evite les basculements multiples
        }
        if (GetAsyncKeyState(VK_RMENU) & 0x8000) goto delay;
    }
    return 0;
}