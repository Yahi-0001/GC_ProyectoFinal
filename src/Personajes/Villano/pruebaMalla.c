#include "Rostro.h"
#include <math.h>

#define MAX_VERTICES (2*CAPACIDAD)
#define MAX_CARAS 400

static int caras[MAX_CARAS][3];
static int usos[MAX_VERTICES][MAX_VERTICES];
static int sentido[MAX_VERTICES][MAX_VERTICES];

/* los puntos del eje central son compartidos por los dos lados */
static int indiceCompleto(int id,int reflejo)
{
	return reflejo < 0 && mallaFacial[id].coordenada.x != 0 ? id+totalNodos : id;
}

/* cuenta aristas, comprueba orientacion y continuidad alrededor de cada vertice */
static int verificarTopologia(int mitad,int exigirCierre)
{
	int n=0,vertices=0,aristas=0,abiertas=0,multiples=0,orientacion=0;
	int usado[MAX_VERTICES]={0};
	memset(usos,0,sizeof(usos));
	memset(sentido,0,sizeof(sentido));
	for(int r=1;r>=-1;r-=2)
	{
		for(int i=0;i<mitad;i++)
		{
			PUNTO p[3]; int ids[3];
			trianguloFacial(i,r,1,1,0,p,ids);
			for(int j=0;j<3;j++)
			{
				if(ids[j]<0 || ids[j]>=totalNodos || n>=MAX_CARAS) return 0;
				caras[n][j]=indiceCompleto(ids[j],r);
				usado[caras[n][j]]=1;
			}
			for(int j=0;j<3;j++)
			{
				int a=caras[n][j],b=caras[n][(j+1)%3];
				if(a==b) return 0;
				int lo=a<b?a:b,hi=a<b?b:a;
				usos[lo][hi]++;
				sentido[lo][hi]+=a<b?1:-1;
			}
			n++;
		}
	}
	for(int a=0;a<MAX_VERTICES;a++)
	{
		vertices+=usado[a];
		for(int b=a+1;b<MAX_VERTICES;b++) if(usos[a][b])
		{
			aristas++;
			abiertas+=usos[a][b]==1;
			multiples+=usos[a][b]>2;
			orientacion+=usos[a][b]==2 && sentido[a][b]!=0;
		}
	}
	printf("%s: V=%d E=%d F=%d Euler=%d abiertas=%d multiples=%d orientacion_incorrecta=%d\n",
		exigirCierre?"Malla cerrada":"Rostro original",vertices,aristas,n,vertices-aristas+n,abiertas,multiples,orientacion);
	if(!exigirCierre) return 1;
	if(abiertas || multiples || orientacion || vertices-aristas+n!=2) return 0;
	/* el enlace de cada vertice debe formar un solo ciclo, no varios abanicos */
	for(int v=0;v<MAX_VERTICES;v++) if(usado[v])
	{
		int vecinos[MAX_VERTICES][2],grado[MAX_VERTICES]={0},inicio=-1,cuenta=0;
		for(int i=0;i<n;i++) for(int j=0;j<3;j++) if(caras[i][j]==v)
		{
			int a=caras[i][(j+1)%3],b=caras[i][(j+2)%3];
			if(grado[a]>=2 || grado[b]>=2) return 0;
			vecinos[a][grado[a]++]=b; vecinos[b][grado[b]++]=a;
			inicio=a;
		}
		for(int i=0;i<MAX_VERTICES;i++) if(grado[i]) { if(grado[i]!=2) return 0; cuenta++; }
		int anterior=-1,actual=inicio,visitados=0;
		do { int sig=vecinos[actual][0]==anterior?vecinos[actual][1]:vecinos[actual][0]; anterior=actual;actual=sig;visitados++; if(visitados>cuenta) return 0; } while(actual!=inicio);
		if(visitados!=cuenta) return 0;
	}
	/* la superficie completa debe ser conexa */
	int cola[MAX_VERTICES],vistos[MAX_VERTICES]={0},fin=0;
	for(int i=0;i<MAX_VERTICES;i++) if(usado[i]) { cola[fin++]=i;vistos[i]=1;break; }
	for(int i=0;i<fin;i++) for(int j=0;j<MAX_VERTICES;j++)
	{
		int a=cola[i]<j?cola[i]:j,b=cola[i]<j?j:cola[i];
		if(!vistos[j] && usos[a][b]) { vistos[j]=1;cola[fin++]=j; }
	}
	if(fin!=vertices) return 0;
	puts("OK: superficie conexa, aristas compartidas y enlace circular de cada vertice");
	return 1;
}

/* comprueba cada faceta de cada expresion y 101 muestras de cada transicion */
static int verificarNormales(void)
{
	double maxError=0,minVol=1e9;
	long comprobadas=0;
	for(int a=1;a<=4;a++) for(int b=1;b<=4;b++)
	{
		for(int k=0;k<=100;k++)
		{
			double volumen=0;
			for(int r=1;r>=-1;r-=2) for(int i=0;i<totalConexiones;i++)
			{
				PUNTO p[3],n; int ids[3];
				trianguloFacial(i,r,a,b,k/100.0f,p,ids);
				if(!normalFacial(p[0],p[1],p[2],&n))
				{
					printf("ERROR: degenerado cara %d lado %d expresiones %d-%d muestra %d\n",i,r,a,b,k);
					return 0;
				}
				double longitud=sqrt((double)n.x*n.x+(double)n.y*n.y+(double)n.z*n.z);
				double error=fabs(longitud-1.0);
				if(!isfinite(error) || error>1e-5) return 0;
				if(error>maxError) maxError=error;
				volumen+=(p[0].x*((double)p[1].y*p[2].z-(double)p[1].z*p[2].y)+p[0].y*((double)p[1].z*p[2].x-(double)p[1].x*p[2].z)+p[0].z*((double)p[1].x*p[2].y-(double)p[1].y*p[2].x))/6.0;
				comprobadas++;
			}
			if(volumen<=0) return 0;
			if(volumen<minVol) minVol=volumen;
		}
		printf("OK: expresiones %d -> %d, 101 muestras\n",a,b);
	}
	printf("OK: %ld normales verificadas; error maximo %.9g; volumen minimo %.6f\n",comprobadas,maxError,minVol);
	return 1;
}

int main(void)
{
	if(!lecturaArchivo(mallaFacial,&totalNodos)) return 1;
	if(totalNodos!=70 || totalConexiones!=123) return 1;
	if(!verificarTopologia(TRIANGULOS_ORIGINALES,0) || !verificarTopologia(totalConexiones,1) || !verificarNormales())
	{
		puts("ERROR: la malla no supera las pruebas");
		return 1;
	}
	puts("OK: pruebas de la malla finalizadas");
	return 0;
}
