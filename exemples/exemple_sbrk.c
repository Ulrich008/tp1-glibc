/* EXEMPLE (exercice 2) : observer sbrk(). Ce programme de demonstration a le droit d'utiliser printf ;
   la bibliotheque que vous ecrivez, elle, n'y a pas droit. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
	void *avant = sbrk(0);                       /* sbrk(0) : ou est la fin du tas aujourd'hui ? */
	void *zone = sbrk(100);                      /* reserve 100 octets : retourne l'ANCIENNE fin du tas */
	void *apres = sbrk(0);

	if (zone == (void *)-1) {                    /* l'echec est (void *)-1, et non NULL */
		perror("sbrk");
		return EXIT_FAILURE;
	}
	printf("avant : %p   zone obtenue : %p   apres : %p\n", avant, zone, apres);
	printf("le tas a grandi de %jd octets\n", (intmax_t)((char *)apres - (char *)avant));

	void *enorme = sbrk(INTPTR_MAX / 2);         /* beaucoup trop grand : doit echouer */
	printf("sbrk(enorme) = %p (%s)\n", enorme, enorme == (void *)-1 ? "echec, comme prevu" : "inattendu");
	return EXIT_SUCCESS;
}
