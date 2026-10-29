#include <stdio.h>
int main()
{
	int i,j,n;
	printf("Tamanho:");
	scanf("%d",&n);
	char rainha[n][n];
	for(i=0;i<n;i++)
	{
		for(j=0;j<n;j++)
		{
			rainha[i][j]='.';
		}
	}
	//rainha mata na diagonal horizontal, vertical e nas diagonais.
	//uma rainha por linha. Verificar coluna, por rainha. Se próxima falhar, remover anterior e tentar em nova posicao.
	
	int posicaox=0,posicaoy=0,achei=0,x,y,certo=0,index=0;
	//subetapas: verificar diagonal "principal" e a "secundária".	
	//DIAGONAL PRINCIPAL
	//não pode ser maior que n e nem menor que 0.
	while(x+i<=n && y+i<=n)
	{
		if(rainha[x+i][y+i]=='Q')
		{
			break;
		}
		i++;
		if(x+i<=n && y+i<=n)
		{
			certo=1;
		}
	}
	while (x-i>=0 && y-i>=0)
	{
		if(rainha[x-i][y-i]=='Q')
		{
			break;
		}
		i++;
		if(x-i>=0 && y-i>=0)
		{
			certo=2;
		}
	}
	i=0;
	//DIAGONAL SECUNDÁRIA
	while(x+i<=n && y-i>=0)
	{
		if(rainha[x+i][y-i]=='Q')
		{
			break;
		}
		i++;
		if(x+i<=n && y-i>=0)
		{
			certo=3;
		}
	}
	i=0;
	while (x-i>=0 && y+i<=n)
	{
		if(rainha[x-i][y+i]=='Q')
		{
			break;
		}
		i++;
		if(x-i>=0 && y+i<=n)
		{
			certo=4;
		}
	}
	if(certo==4)
	{
		//achei um lugar!
		rainha[x][y]='Q';
		posicaox=0;
		posicaoy=0;
		index++;
		if(index<=n)
			{
			achei=3;
			}
	}
	//se não achar a possibilidade?
	//resolução: recomeçar com Q numa posicao +1.
	
	//IMPRESSÃO DO RESULTADO FINAL
	for(i=0;i<n;i++)
	{
		for(j=0;j<n;j++)
		{
			printf("%c ",rainha[i][j]);
		}
		printf("\n");
	}
	return 0;
}