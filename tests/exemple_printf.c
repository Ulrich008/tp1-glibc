/* Programme d'essai des exercices 14 a 16 : observer les write() de mini_printf avec strace. */
#include "mini_lib.h"

int main(void)
{
	mini_printf("ligne 1\n");                /* se termine par '\n' : write immediat */
	mini_printf("ligne 2\n");
	mini_printf("sans retour a la ligne, ");   /* reste dans le tampon... */
	mini_printf("suite de la ligne");
	mini_printf("\n");                       /* ... jusqu'ici */
	mini_printf("fin sans retour");           /* pas de '\n' final : seul mini_exit peut l'afficher */
	mini_exit(0);
	return 0;
}
