#include <easyx.h>
#include "game.h"

void main()
{
	initgraph(1280, 860);

	CGame g;
	g.initGame();
	g.runGame();
	g.closeGame();
	
	closegraph();
}
