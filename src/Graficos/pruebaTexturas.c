#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "texturas.h"

int main(void)
{
	static unsigned char a[LADO_TEXTURA*LADO_TEXTURA*3],b[LADO_TEXTURA*LADO_TEXTURA*3];
	const char *nombres[]={"muro","piso","madera","piedra","pasto","tela"};
	for(int t=0;t<TOTAL_TEXTURAS_GC;t++)
	{
		generarTexturaGC(t,a); generarTexturaGC(t,b);
		assert(memcmp(a,b,sizeof(a))==0);
		int min=255,max=0;
		for(unsigned i=0;i<sizeof(a);i+=3)
		{
			if(a[i]<min) min=a[i];
			if(a[i]>max) max=a[i];
		}
		assert(max-min>=8);
		for(int otro=0;otro<t;otro++)
		{
			generarTexturaGC(otro,b);
			assert(memcmp(a,b,sizeof(a))!=0);
		}
		int niveles=1;
		for(int lado=LADO_TEXTURA;lado>1;lado/=2)
		{
			reducirTexturaGC(a,b,lado);
			int mitad=lado/2;
			for(int y=0;y<mitad;y++) for(int x=0;x<mitad;x++) for(int c=0;c<3;c++)
			{
				int i=(2*y*lado+2*x)*3+c;
				int suma=a[i]+a[i+3]+a[i+lado*3]+a[i+lado*3+3];
				assert(b[(y*mitad+x)*3+c]==(suma+2)/4);
			}
			memcpy(a,b,mitad*mitad*3);
			niveles++;
		}
		assert(niveles==8);
		printf("OK: %s - textura reproducible, distinta y 8 niveles de mipmap\n",nombres[t]);
	}
	puts("Pruebas de texturas finalizadas.");
	return 0;
}
