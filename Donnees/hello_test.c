/* Test minimal : affiche une boîte de dialogue. Sert à vérifier que le chargeur Windows accepte les exe fabriqués par mkpe.py */
typedef unsigned short W16;
__declspec(dllimport) int MessageBoxW(void *, const W16 *, const W16 *, unsigned);
__declspec(dllimport) void ExitProcess(unsigned);
void mainCRTStartup(void) { static const W16 t[] = {'T','e','s','t',' ','O','K',0}; MessageBoxW(0, t, t, 0); ExitProcess(0); }
