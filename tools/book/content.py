# -*- coding: utf-8 -*-
"""Textos del libro en los dos idiomas. Los comandos son siempre en inglés.
Un paso es (comando, texto_es, texto_en). layout: A = 2 páginas; F = 4 páginas,
lámina a sangre; D = 4 páginas, lámina sobre fondo oscuro."""

UI = {
 'es': dict(title='Jugando a The Hobbit', pre='Jugando a', sub='Solución ilustrada de la aventura de 1982 en veintitrés acuarelas',
   screen='En pantalla', steps='Escribe', ql='La misma escena en un Sinclair QL: 256 × 128 puntos y ocho colores.',
   tip='Consejo', save='Buen momento para guardar', plate='Lámina'),
 'en': dict(title='Playing The Hobbit', pre='Playing', sub='An illustrated solution to the 1982 adventure in twenty-three watercolours',
   screen='On screen', steps='Type', ql='The same scene on a Sinclair QL: 256 × 128 pixels, eight colours.',
   tip='Tip', save='A good moment to save', plate='Plate'),
}

INTRO = {
'es': ('Antes de abrir la puerta verde', [
 'En 1982 un juego cabía en una cinta de casete, y en una de ellas cabía la Tierra Media. <i>The Hobbit</i>, escrito por Philip Mitchell y Veronika Megler en Beam Software y publicado por Melbourne House, entendía frases enteras, dibujaba sus paisajes línea a línea y, sobre todo, no te esperaba: Gandalf entraba y salía cuando le parecía, los trasgos patrullaban sus túneles y Thorin se sentaba a cantar sobre el oro en el peor momento posible.',
 'Quien jugó entonces recuerda aquellas imágenes mucho mejor de lo que eran. Este libro las pinta como se recuerdan. Son veintitrés acuarelas, una por cada escena ilustrada del juego, colocadas en el orden en que las encontrarás si sigues el camino.',
 'Porque también es un camino. Junto a cada lámina están las órdenes exactas que llevan de un cuadro al siguiente, desde el agujero de Bilbo hasta el tesoro del dragón y de vuelta a casa. La ruta se trazó para pasar por todas las láminas sin dejarse ninguna, y se ha jugado de principio a fin, muchas veces, antes de imprimirla.',
 'Puedes leerlo con el teclado delante o en un sillón, sin ordenador. En los dos casos, empieza igual: hay un mago en el recibidor, tiene un mapa que no sabe leer, y la puerta está cerrada.']),
'en': ('Before you open the green door', [
 'In 1982 a game fitted on a cassette, and one of those cassettes held Middle-earth. <i>The Hobbit</i>, written by Philip Mitchell and Veronika Megler at Beam Software and published by Melbourne House, understood whole sentences, drew its landscapes line by line and, above all, did not wait for you: Gandalf came and went as he pleased, goblins patrolled their tunnels, and Thorin sat down to sing about gold at the worst possible moment.',
 'Those who played it then remember the pictures as far better than they were. This book paints them the way they are remembered. There are twenty-three watercolours, one for each illustrated scene in the game, placed in the order you will meet them if you follow the road.',
 'Because it is a road, too. Beside each plate are the exact commands that lead from one painting to the next, from Bilbo’s hole to the dragon’s treasure and home again. The route was drawn to pass through every plate without missing one, and it was played from beginning to end, many times, before it was printed.',
 'You can read it at the keyboard or in an armchair with no computer in sight. Either way it starts the same: there is a wizard in the hall, he has a map he cannot read, and the door is shut.']),
}

HOWTO = {
'es': ('Cómo hablar con el juego', 'El juego solo entiende inglés, o más bien «Inglish», como lo llamaba su manual. No hace falta saber mucho.', [
 ('OPEN DOOR', 'Un verbo y un objeto bastan casi siempre. Los artículos sobran.'),
 ('EAST', 'Para moverte, escribe la dirección o su inicial: N, S, E, W. También UP (U) y DOWN (D).'),
 ('SW', 'Las diagonales, siempre abreviadas: NE, NW, SE, SW. La palabra SOUTHWEST entera falla: el juego la lee como SOUTH.'),
 ('SAY TO THORIN "CARRY ME"', 'Para pedir algo a un personaje, entre comillas. Si responde «no» o no hace caso, repite: acaban cediendo.'),
 ('WAIT', 'Deja pasar un turno. Muchas puertas de esta historia solo se abren para quien sabe esperar.'),
 ('LOOK', 'Vuelve a describir el lugar. INVENTORY (o I) enseña lo que llevas.'),
 ('SAVE', 'Guarda la partida; LOAD la recupera. SCORE dice qué porcentaje de la aventura has dominado.'),
 ]),
'en': ('How to talk to the game', 'The game understands English, or rather “Inglish”, as its manual called it. You will not need much of it.', [
 ('OPEN DOOR', 'A verb and an object are nearly always enough. Leave out the articles.'),
 ('EAST', 'To move, type the direction or its initial: N, S, E, W. Also UP (U) and DOWN (D).'),
 ('SW', 'Always abbreviate the diagonals: NE, NW, SE, SW. The full word SOUTHWEST fails: the game reads it as SOUTH.'),
 ('SAY TO THORIN "CARRY ME"', 'To ask a character for something, put it in quotes. If the answer is “no”, or nothing happens, repeat: they give in.'),
 ('WAIT', 'Lets a turn go by. Many doors in this story open only to those who know how to wait.'),
 ('LOOK', 'Describes the place again. INVENTORY (or I) lists what you carry.'),
 ('SAVE', 'Saves the game; LOAD brings it back. SCORE tells you what percentage of the adventure you have mastered.'),
 ]),
}

RULES = {
'es': ('Cinco reglas para volver vivo', [
 ('No hay dos partidas iguales.', 'Los personajes se mueven por su cuenta. Los comandos de este libro son los correctos, pero el número de WAIT cambia: por eso indicamos siempre qué mensaje hay que esperar.'),
 ('Guarda a menudo.', 'La hoja junto a un comando señala los mejores momentos. Un trasgo puede acabar contigo de un golpe, sin que hayas hecho nada mal.'),
 ('El mapa es de Elrond.', 'En cada partida falta un camino, y solo aparece cuando Elrond lee el mapa. Si te lo saltas, puedes encontrarte un muro donde este libro dibuja una salida.'),
 ('El anillo dura poco.', 'Te hace invisible entre dos turnos y unos diez. Si WEAR RING contesta <span class="scr">i do not see the ring here</span>, es buena señal: aún lo llevas puesto.'),
 ('Que te capturen no es perder.', 'A veces es el camino más corto. Lee la escena de la mazmorra correspondiente y sigue desde allí.'),
 ], 'Cómo leer las láminas', 'Cada escena trae su número en el mapa, el mensaje con el que la reconocerás en pantalla y los comandos, en orden. Cuando una orden se repite, el texto dice hasta cuándo.'),
'en': ('Five rules for coming back alive', [
 ('No two games are alike.', 'The characters move on their own. The commands in this book are the right ones, but the number of WAITs changes: that is why we always tell you which message to wait for.'),
 ('Save often.', 'The leaf beside a command marks the best moments. A goblin can finish you with one blow when you have done nothing wrong.'),
 ('The map is for Elrond.', 'In every game one path is missing, and it appears only when Elrond reads the map. Skip him and you may find a wall where this book draws a way out.'),
 ('The ring does not last.', 'It makes you invisible for anything from two turns to about ten. If WEAR RING answers <span class="scr">i do not see the ring here</span>, that is good news: you are still wearing it.'),
 ('Being captured is not losing.', 'Sometimes it is the shortest way. Turn to the dungeon you have landed in and carry on from there.'),
 ], 'How to read the plates', 'Each scene gives its number on the map, the message by which you will know it on screen, and the commands in order. When an order has to be repeated, the text says until when.'),
}

S = []
def scene(img, layout, accent, screen, es, en, steps, tip=None, crop=None):
    """es/en = (título, texto). tip = (es, en)."""
    S.append(dict(img=img, layout=layout, accent=accent, screen=screen, es=es, en=en, steps=steps, tip=tip, crop=crop))
SAVE = 'SAVE'

scene('01', 'A', '#2f6b3c', 'you are in a comfortable tunnel like hall',
 ('Un agujero confortable', 'Todo empieza en casa, y todo terminará aquí. Fíjate en el cofre de madera: es el único sitio del mundo donde el tesoro del dragón estará a salvo, y tu misión es volver a llenarlo. Gandalf te entrega un mapa curioso que nadie en esta habitación sabe leer.'),
 ('A comfortable hole', 'Everything begins at home, and everything will end here. Take note of the wooden chest: it is the one place in the world where the dragon’s treasure will be safe, and your quest is to come back and fill it. Gandalf hands you a curious map that nobody in this room can read.'),
 [('OPEN DOOR', 'Abre la puerta redonda y verde. Si Gandalf se adelanta, ya estará abierta.', 'Opens the round green door. If Gandalf gets there first, it will be open already.'),
  ('EAST', 'Sal al mundo. Thorin te seguirá, y conviene que lo haga.', 'Step out into the world. Thorin will follow you, and you want him to.')])
scene('15', 'A', '#8a6412', 'you are in a gloomy empty land with dreary hills ahead',
 ('Las Tierras Solitarias', 'Trigo, viento y un solo árbol. Gandalf tiene aquí una manía: te quita el mapa, lo mira, pregunta qué es y te lo devuelve unos turnos después. No lo pierdas de vista hasta recuperarlo, porque sin ese mapa la aventura puede no tener salida.'),
 ('The Lonelands', 'Wheat, wind and a single tree. Gandalf has a habit here: he takes your map, looks at it, asks what it is and gives it back a few turns later. Do not let him out of your sight until he does, because without that map the adventure may have no way out.'),
 [('INVENTORY', '¿Llevas el mapa? Si lo tiene Gandalf, escribe WAIT a su lado hasta que lo devuelva.', 'Do you have the map? If Gandalf has it, type WAIT beside him until he returns it.'),
  ('EAST', 'Hacia el resplandor de una hoguera.', 'Towards the glow of a fire.')])
scene('13', 'A', '#8f2a1c', 'you are in the trolls clearing',
 ('El claro de los trolls', 'Una olla al fuego, troncos dispuestos como bancos y dos trolls que discuten si das para un bocado. Uno lleva una llave grande que vas a necesitar, pero no ahora: quedarse aquí de noche es entrar en el menú. Pasa de largo.'),
 ('The trolls’ clearing', 'A pot on the fire, logs set out like benches, and two trolls debating whether you would make a mouthful. One of them carries a large key that you will need, but not now: to linger here by night is to join the menu. Keep walking.'),
 [('NORTH', 'Sin detenerte ni un turno. Los trolls no perdonan la segunda visita nocturna.', 'Without stopping for a single turn. The trolls do not forgive a second visit in the dark.')])
scene('03', 'A', '#a3241d', 'you are in a hidden path with trolls foot prints',
 ('El sendero escondido', 'Un camino de hojas rojas sube entre las raíces hasta una puerta de piedra cerrada. No hay nada que hacer aquí salvo la cosa más difícil para un aventurero: no hacer nada. Espera a que salga el sol y deja que la luz se ocupe de los trolls.'),
 ('The hidden path', 'A trail of red leaves climbs between the roots to a locked door of rock. There is nothing to do here except the hardest thing for any adventurer: nothing. Wait for the sun to rise and let the light deal with the trolls.'),
 [('WAIT', 'Repite hasta leer <span class="scr">day dawns</span>.', 'Repeat until you read <span class="scr">day dawns</span>.'),
  ('SOUTH', 'Vuelve al claro, ya de día.', 'Back to the clearing, now in daylight.')])
scene('23', 'A', '#14606a', 'you are in a clearing with two stone trolls',
 ('El claro, de día', 'El mismo lugar, otra luz. Donde hubo dos trolls hambrientos quedan dos estatuas de piedra, y en la hierba, a tu alcance, la llave que guardaban. El juego original solo cambiaba los colores del dibujo; bastaba para respirar.'),
 ('The clearing by day', 'The same place in another light. Where two hungry trolls stood there are two stone statues, and in the grass, within reach, the key they guarded. The original game merely changed the colours of the drawing; it was enough to make you breathe again.'),
 [('TAKE LARGE KEY', 'La llave de los trolls. Si el mapa está en el suelo, recógelo: TAKE MAP.', 'The trolls’ key. If the map is on the ground, pick it up: TAKE MAP.'),
  ('NORTH', 'De nuevo al sendero.', 'Back to the path.'),
  ('UNLOCK DOOR', 'La llave gira en la roca.', 'The key turns in the rock.'),
  ('OPEN DOOR', '', ''), ('NORTH', 'Entra en la cueva.', 'Into the cave.')])
scene('08', 'D', '#c2571a', 'you are in the trolls cave',
 ('La cueva de los trolls', 'Aquí vivían. El caldero sigue hirviendo sobre la nieve, y el último invitado señala con su antorcha una moraleja sobre aceptar cenas de desconocidos. Entre los huesos hay dos cosas que cambian el viaje: una espada corta y una cuerda.<br><br>La cuerda parece poca cosa. Guárdala bien: dentro de un rato, a la orilla de un río negro, será lo más valioso que lleves.<br><br>Después baja hasta Rivendel. No tiene lámina, pero sí a la única persona capaz de leer el mapa. Lo que Elrond descifra cambia con cada partida: en una revela el paso de las Montañas Nubladas; en otra, la entrada al Bosque Negro o la pasarela de la Ciudad del Lago. Hasta que lo lee en voz alta, ese camino no existe.'),
 ('The trolls’ cave', 'This is where they lived. The cauldron still boils over the snow, and the last guest points with his torch at a moral about accepting dinner from strangers. Among the bones lie two things that change the journey: a short sword and a rope.<br><br>The rope looks like nothing much. Look after it: before long, on the bank of a black river, it will be the most valuable thing you own.<br><br>Then go down to Rivendell. It has no plate, but it has the only person who can read the map. What Elrond deciphers changes from game to game: in one it is the pass through the Misty Mountains; in another, the way into Mirkwood or the walkway to Lake-town. Until he reads it aloud, that path does not exist.'),
 [('TAKE SWORD', 'La espada corta y resistente.', 'The short strong sword.'), ('TAKE ROPE', 'La cuerda.', 'The rope.'),
  ('SOUTH', 'Al sendero. Si la puerta se ha cerrado, OPEN DOOR.', 'To the path. If the door has closed, OPEN DOOR.'), ('SOUTH', 'Al claro.', 'To the clearing.'),
  ('SE', 'A Rivendel, la casa de Elrond.', 'To Rivendell, the house of Elrond.'),
  ('SAY TO ELROND "READ MAP"', 'Repite hasta que responda con un camino: <span class="scr">go east from…</span>', 'Repeat until he answers with a path: <span class="scr">go east from…</span>'),
  ('WAIT', 'Opcional: Elrond suele ofrecerte algo de comer (EAT LUNCH).', 'Optional: Elrond will usually offer you something to eat (EAT LUNCH).'),
  (SAVE, '', ''),
  ('EAST', 'A las Montañas Nubladas.', 'To the Misty Mountains.'), ('EAST', 'Al desfiladero.', 'To the narrow ledge.')],
 ('Si Elrond no hace nada, es que no tienes el mapa. Mira tu INVENTORY; si lo lleva Thorin o Gandalf, pídeselo o espera a que lo suelte.',
  'If Elrond does nothing, you do not have the map. Check your INVENTORY; if Thorin or Gandalf has it, ask for it or wait until it is handed back.'))
scene('04', 'A', '#9a3226', 'you are in a narrow place with a dreadful drop into a dim valley',
 ('El paso angosto', 'Una cornisa roja, una luna fina y un abismo del que nadie ha medido el fondo. Al norte hay una cueva seca y muy cómoda. Demasiado cómoda. En su suelo hay una grieta insignificante por la que salen trasgos, y esta vez conviene dejarse atrapar.'),
 ('The narrow place', 'A red ledge, a thin moon and a drop nobody has ever measured. To the north is a dry and very comfortable cave. Too comfortable. There is an insignificant crack in its floor through which goblins climb out, and for once it pays to be caught.'),
 [('NORTH', 'Entra en la gran cueva seca.', 'Enter the large dry cave.'),
  ('WAIT', 'Repite hasta que un trasgo te capture. Sí, va en serio.', 'Repeat until a goblin captures you. Yes, really.')])
scene('11', 'D', '#c08a00', 'you are in the goblins dungeon',
 ('La mazmorra de los trasgos', 'Paredes de piedra amarilla, una puerta que solo se abre desde fuera y una ventana demasiado alta. Es el rompecabezas más famoso del juego, y su solución es una lección de humildad: tú no puedes salir de aquí, pero Thorin sí, y puede llevarte en brazos.<br><br>Llegará al cabo de unos turnos, porque también a él lo atrapan. Pídele que abra la ventana, pídele que te coja y pídele que vaya al oeste. En ese orden. Si le mandas al oeste antes de que te haya cogido, se irá sin ti, cantando.<br><br>Volverás a esta celda más de una vez. No es un fracaso: por los túneles patrullan muchos trasgos y todos te traen al mismo sitio. Repite la fuga y sigue.'),
 ('The goblins’ dungeon', 'Walls of yellow stone, a door that opens only from outside and a window that is too high. It is the most famous puzzle in the game, and its answer is a lesson in humility: you cannot get out of here, but Thorin can, and he can carry you.<br><br>He will turn up after a few turns, because they catch him too. Ask him to open the window, ask him to pick you up and ask him to go west. In that order. Send him west before he has hold of you and he will leave on his own, singing.<br><br>You will see this cell more than once. That is not failure: many goblins patrol the tunnels, and all of them bring you to the same place. Repeat the escape and carry on.'),
 [('WAIT', 'Hasta que aparezca Thorin.', 'Until Thorin appears.'),
  ('SAY TO THORIN "OPEN WINDOW"', 'Si ya está abierta, no hará nada.', 'If it is already open, he will do nothing.'),
  ('SAY TO THORIN "CARRY ME"', 'Repite hasta leer que Thorin te lleva.', 'Repeat until you read that Thorin carries you.'),
  ('SAY TO THORIN "WEST"', 'Repite hasta salir al pasadizo oscuro y sinuoso.', 'Repeat until you are out in the dark winding passage.'),
  ('SW', 'Baja de sus brazos y ve a la gran caverna.', 'Out of his arms and into the big cavern.')],
 ('Hay un tesoro escondido bajo la arena. DIG SAND descubre una trampilla y BREAK TRAP DOOR, con paciencia, la rompe: debajo está la pequeña llave que fue de Thráin, y Thorin se la quedará. No hace falta para esta ruta.',
  'Something is hidden under the sand. DIG SAND uncovers a trap door and BREAK TRAP DOOR, with patience, breaks it: below lies the small key that was Thrain’s, and Thorin will keep it. This route does not need it.'))
scene('17', 'F', '#a86a00', 'you are in a big cavern with torches along the walls',
 ('La gran caverna', 'Seis antorchas y un túnel que se traga la luz. A partir de aquí todos los pasadizos se llaman igual, «the dark stuffy passage», y el juego confía en que te pierdas. No te pierdas: copia las órdenes una a una.<br><br>En algún lugar de esa oscuridad hay un anillo de oro. Su dueño, Gollum, anda cerca y propone acertijos cuyo premio por fallar es morir estrangulado. No contestes. Coge el anillo, póntelo y vete.<br><br>Con el anillo puesto los trasgos no te ven, pero tampoco Thorin. No importa: ha cumplido. Lo que queda de viaje puedes hacerlo solo.<br><br>La salida es la puerta trasera, y da a un claro sin árboles. Más allá está la casa de Beorn, con algo de comida detrás de una cortina.'),
 ('The big cavern', 'Six torches and a tunnel that swallows the light. From here on every passage has the same name, “the dark stuffy passage”, and the game is counting on you to get lost. Do not: copy the orders one by one.<br><br>Somewhere in that darkness lies a golden ring. Its owner, Gollum, is close by and offers riddles where the prize for a wrong answer is to be strangled. Do not answer. Take the ring, put it on and go.<br><br>While you wear it the goblins cannot see you, but neither can Thorin. No matter: he has done his part. You can make the rest of the journey alone.<br><br>The way out is the back door, and it opens on a treeless clearing. Beyond it is Beorn’s house, with some food behind a curtain.'),
 [('DOWN · NORTH · SE · EAST', 'Hacia el anillo. Un comando cada vez.', 'To the ring. One command at a time.'),
  ('TAKE RING', 'Si lo tiene Gollum: KILL GOLLUM WITH SWORD y vuelve a intentarlo.', 'If Gollum has it: KILL GOLLUM WITH SWORD, then try again.'),
  ('WEAR RING', '', ''),
  ('NORTH · SE · WEST', 'Hacia la salida.', 'Towards the way out.'), ('WEAR RING', 'Por si ha dejado de hacer efecto.', 'In case it has worn off.'),
  ('NORTH · DOWN · SOUTH', '', ''), ('WEAR RING', '', ''),
  ('WEST · EAST · UP', 'Al aire libre. Si la puerta está cerrada, OPEN DOOR.', 'Into the open air. If the door is shut, OPEN DOOR.'), (SAVE, '', ''),
  ('EAST · EAST', 'A la casa de Beorn.', 'To Beorn’s house.'),
  ('OPEN CURTAIN', '', ''), ('OPEN CUPBOARD', '', ''), ('TAKE FOOD', '', ''), ('EAT FOOD', 'Repone fuerzas.', 'Restores your strength.'),
  ('NORTH', 'Hacia el rumor del agua.', 'Towards the sound of water.')],
 ('¿Capturado ya con el anillo en el bolsillo? Sal de la mazmorra con Thorin y toma el atajo: SW, DOWN, WEAR RING, WEST, EAST, UP.',
  'Caught with the ring already in your pocket? Leave the dungeon with Thorin and take the short cut: SW, DOWN, WEAR RING, WEST, EAST, UP.'))
scene('02', 'A', '#2b6a8f', 'you are at the great river',
 ('El Gran Río', 'Después de tanta piedra, un respiro. Meandros azules, campos segados, humo en una chimenea. Es un desvío pequeño, pero el juego lo premia y tú te lo has ganado. Recuerda este sitio: a la vuelta será tu atajo a las montañas.'),
 ('The Great River', 'After so much stone, a breath of air. Blue meanders, mown fields, smoke from a chimney. It is a small detour, but you have earned it. Remember this place: on the way back it will be your short cut to the mountains.'),
 [('LOOK', 'Sin prisa. Aquí nadie te persigue… casi nunca.', 'Take your time. Nobody hunts you here… almost never.'),
  ('EAST', 'Hacia la puerta del bosque.', 'To the forest gate.')])
scene('09', 'A', '#9c3a2a', 'you are at the gate to mirkwood',
 ('La Puerta del Bosque', 'Una empalizada, un tejadillo rojo y un portón entreabierto. Es el último lugar amable en mucho tiempo. Hacia el sur sale el camino del bosque, el que tomarás de regreso; por ahora sigue hacia el este, donde el mapa de Elrond promete un sendero.'),
 ('The Forest Gate', 'A palisade, a small red roof and a gate left ajar. It is the last friendly place for a long while. To the south runs the forest road, the one you will take home; for now keep east, where Elrond’s map promises a path.'),
 [(SAVE, '', ''), ('EAST', 'Si el juego dice que no puedes, falta algo: vuelve a Rivendel y que Elrond lea el mapa.', 'If the game says you cannot, something is missing: go back to Rivendell and have Elrond read the map.')])
scene('18', 'F', '#a01f2b', 'you are in the bewitched gloomy place',
 ('El lugar embrujado', 'Una luna roja y ramas que parecen inclinarse para mirar. Al otro lado corre un río negro. No lo bebas ni lo cruces a nado: duerme a quien lo toca, y quien se duerme en él no despierta.<br><br>Mira a la otra orilla y verás una barca. Ahora entiendes la cuerda. Lánzala las veces que haga falta: a veces se queda corta, a veces cae en la barca y resbala. Cuando por fin aguante, tira.<br><br>La barca viene sola y te lleva sola, como todo en este bosque. Al otro lado cuelga una telaraña del tamaño de una puerta. Rómpela y cruza enseguida, porque sus dueñas ya la están remendando.'),
 ('The bewitched place', 'A red moon, and branches that seem to lean in for a better look. Beyond them runs a black river. Do not drink it and do not swim it: it sends to sleep whoever touches it, and those who fall asleep in it do not wake.<br><br>Look across to the far bank and you will see a boat. Now you understand the rope. Throw it as often as it takes: sometimes it falls short, sometimes it lands in the boat and slides out. When at last it holds, pull.<br><br>The boat comes by itself and carries you by itself, like everything in this forest. On the other side hangs a web the size of a door. Break it and go through at once, for its owners are already mending it.'),
 [('EAST', 'A la orilla oeste del río negro.', 'To the west bank of the black river.'), ('LOOK ACROSS RIVER', 'Ahí está la barca.', 'There is the boat.'),
  ('THROW ROPE ACROSS RIVER', 'Repite hasta que caiga en la barca y no resbale.', 'Repeat until it lands in the boat and does not slide out.'),
  ('PULL ROPE', 'La barca se acerca.', 'The boat glides over.'), ('CLIMB INTO BOAT', 'Cruza sin remos.', 'It crosses without oars.'), ('CLIMB OUT', '', ''),
  ('EAST', 'Al bosque verde.', 'To the green forest.'), ('BREAK WEB', 'Hasta que se rompa.', 'Until it breaks.'), ('NE', 'Rápido, antes de que la remienden.', 'Quickly, before it is mended.')],
 ('Si un elfo del bosque te captura por aquí, enhorabuena: te ahorra la telaraña y la puerta mágica. Sigue en la lámina 15.',
  'If a wood elf captures you hereabouts, congratulations: you are spared the web and the magic door. Carry on at plate 15.'))
scene('21', 'A', '#a11818', 'you are in a place of black spiders',
 ('El lugar de las arañas negras', 'No la mires a los ojos: tiene demasiados. Estás dentro de la telaraña y se cierra a tu alrededor. No hay turno que perder, ni para mirar el inventario. Rompe los hilos y sal hacia el norte; al este solo hay un pantano del que nadie vuelve.'),
 ('A place of black spiders', 'Do not look it in the eye: it has too many. You are inside the web and it is closing around you. There is no turn to waste, not even to check what you carry. Break the threads and leave to the north; to the east is only a bog from which nobody returns.'),
 [('BREAK WEB', 'Hasta que se rompa.', 'Until it breaks.'), ('NORTH', 'De inmediato.', 'At once.')])
scene('14', 'A', '#40651f', 'you are in an elvish clearing with levelled ground and logs',
 ('El claro de los elfos', 'Robles viejos, troncos para sentarse, silencio. Aquí hay una puerta mágica que ninguna llave abre. Con el anillo puesto, examínala y espera: cuando pase un elfo, cuélate detrás. Al otro lado, en los salones, hazte invisible y espera otra vez.'),
 ('The elvish clearing', 'Old oaks, logs to sit on, silence. There is a magic door here that no key will open. Wearing the ring, examine it and wait: when an elf sweeps past, slip in behind. On the far side, in the great halls, turn invisible and wait again.'),
 [('WEAR RING', '', ''), ('EXAMINE DOOR', 'Debe avisar de que se acercan elfos.', 'It should warn of elves approaching.'),
  ('WAIT', 'Hasta <span class="scr">the magic door opens</span>.', 'Until <span class="scr">the magic door opens</span>.'), ('NE', 'A los grandes salones.', 'Into the great halls.'),
  ('WEAR RING', '', ''), ('WAIT', 'Hasta <span class="scr">someone opens the red door</span>.', 'Until <span class="scr">someone opens the red door</span>.'), ('EAST', 'A la mazmorra. ¿No se abre? SOUTH baja directo a la bodega.', 'To the dungeon. It never opens? SOUTH leads straight to the cellar.')])
scene('12', 'A', '#a3161b', 'you are in a dark dungeon in the elvenkings halls',
 ('La mazmorra del Rey Elfo', 'La misma arquitectura que la de los trasgos, pero en rojo: los elfos tienen mejor gusto y la misma falta de hospitalidad. No hay que forzar nada. El mayordomo abre la puerta en cada ronda; solo tienes que ser invisible cuando lo haga.'),
 ('The Elvenking’s dungeon', 'The same architecture as the goblins’, but in red: elves have better taste and just as little hospitality. Nothing needs forcing. The butler opens the door on every round; you only have to be invisible when he does.'),
 [('KILL WARG WITH SWORD', 'Solo si un huargo anda suelto. Repite, y adelántate a él.', 'Only if a warg is loose. Repeat, and strike before he does.'),
  ('WAIT', 'Hasta <span class="scr">unlocks the red door</span>.', 'Until <span class="scr">unlocks the red door</span>.'),
  ('WEAR RING', 'En ese mismo instante.', 'At that very moment.'), ('SW', 'La puerta se abre y tú ya estás fuera.', 'The door opens and you are already out.')])
scene('16', 'D', '#2a7f86', 'the cellar where the king keeps his barrels of wine',
 ('La bodega del Rey', 'Barriles, telarañas y una trampilla abierta sobre un agua que brilla. El mayordomo bebe un trago, cierra el barril, abre la trampilla, tira el barril al río, cierra y vuelve a empezar. Es el reloj más exacto de la Tierra Media.<br><br>Tu fuga cabe en un solo turno: el que va desde que el barril cae hasta que la trampilla se cierra. No saltes al agua sin barril: la corriente te estrellaría contra la reja.<br><br>Mientras esperas, no dejes que te vea. Si lo hace te llevará a la mazmorra roja; vuelve a la lámina anterior y repite la salida. Nadie lleva la cuenta.'),
 ('The King’s cellar', 'Barrels, cobwebs and a trap door open over shining water. The butler takes a drink, closes the barrel, opens the trap door, throws the barrel into the river, shuts it and starts again. He is the most accurate clock in Middle-earth.<br><br>Your escape fits into a single turn: the one between the barrel falling and the trap door closing. Do not jump into the water without a barrel: the current would dash you against the portcullis.<br><br>While you wait, do not let him see you. If he does he will take you to the red dungeon; go back to the previous plate and repeat the escape. Nobody is counting.'),
 [('WEAR RING', 'Repítelo cada tres turnos.', 'Repeat it every three turns.'),
  ('WAIT', 'Hasta <span class="scr">throws the barrel through the large trap door</span>.', 'Until <span class="scr">throws the barrel through the large trap door</span>.'),
  ('JUMP ONTO BARREL', 'Sin pensarlo. El río te deja a la orilla del Lago Largo.', 'Without thinking. The river leaves you on the shore of the Long Lake.'), (SAVE, '', ''),
  ('EAST', 'A la ciudad construida sobre el agua.', 'To the town built on the water.')],
 ('¿Llegas tarde y el barril ya se ha ido? Espera: el mayordomo traerá otro y la ronda empezará de nuevo.',
  'Too late, and the barrel has already gone? Wait: the butler will bring another and the round will start again.'))
scene('10', 'F', '#a5321f', 'you are in a wooden town in the middle of long lake',
 ('La Ciudad del Lago', 'Tejados rojos, pasarelas y montañas nevadas del revés en el agua. Entre los vecinos hay un hombre serio con un arco y una sola flecha. Se llama Bardo y es la persona más importante de esta historia, aunque lleve tu nombre en la portada.<br><br>Podrías quitarle el arco e intentarlo tú. No lo hagas: eres un tirador pésimo. Lo que necesitas es que Bardo llegue a la Montaña, y Bardo solo camina cuando se lo dicen.<br><br>Mándalo por delante y síguelo, dirección por dirección. Si contesta <span class="scr">no</span>, repite la frase. Ha dicho que no a gente más alta que tú y siempre acaba cediendo.'),
 ('Lake-town', 'Red roofs, walkways and snowy mountains upside down in the water. Among the townsfolk is a grave man with a bow and a single arrow. His name is Bard, and he is the most important person in this story, whatever it says on the cover.<br><br>You could take his bow and try it yourself. Do not: you are a dreadful shot. What you need is for Bard to reach the Mountain, and Bard walks only when he is told to.<br><br>Send him ahead and follow, one direction at a time. If he answers <span class="scr">no</span>, repeat the sentence. He has said no to taller people than you, and he always gives in.'),
 [('SAY TO BARD "WEST"', 'Hasta leer <span class="scr">bard goes west</span>. Lo mismo con cada orden.', 'Until you read <span class="scr">bard goes west</span>. The same with every order.'), ('WEST', 'Tras él, al Lago Largo.', 'After him, to the Long Lake.'),
  ('SAY TO BARD "NORTH"', '', ''), ('NORTH', 'Al río, contra la corriente.', 'To the river, against the current.'),
  ('SAY TO BARD "UP"', '', ''), ('UP', 'A la tierra que quemó el dragón.', 'To the land the dragon burned.')],
 ('¿Desde el Lago no puedes ir al este? El camino que faltaba en tu partida era este. Solo la lectura de Elrond lo hace aparecer.',
  'You cannot go east from the Lake? This was the path missing from your game. Only Elrond’s reading makes it appear.'))
scene('05', 'A', '#8c4a22', 'you are in a bleak barren land that was once green',
 ('La Desolación del Dragón', 'Hubo un tiempo en que esto era verde. Quedan dos árboles quemados, grietas y un sol pálido que no calienta. Bardo no hace comentarios. Tú tampoco deberías: da la última orden y él hará el resto del camino por su cuenta.'),
 ('The Desolation of the Dragon', 'There was a time when all this was green. What is left are two burnt trees, cracked earth and a pale sun that gives no warmth. Bard makes no comment. Nor should you: give the last order and he will walk the rest of the way on his own.'),
 [('SAY TO BARD "NORTH"', 'A partir de aquí no se detendrá hasta la guarida.', 'From here he will not stop until he reaches the lair.'), ('NORTH', 'A las ruinas de Valle.', 'To the ruins of Dale.')])
scene('07', 'A', '#27407c', 'you are in the ruins of the town of dale',
 ('Las ruinas de Valle', 'Una torre en pie, un tejado sin tejas y el reflejo de la luna donde antes había mercado. Bardo ya ha pasado hacia el norte. Es la última pausa tranquila del viaje, y el mejor momento del libro para guardar la partida.'),
 ('The ruins of Dale', 'One tower standing, a roof without tiles and the moon’s reflection where there used to be a market. Bard has already gone on to the north. This is the last quiet pause of the journey, and the best moment in the book to save your game.'),
 [(SAVE, 'De verdad. Hazlo.', 'We mean it.'), ('NORTH', 'A la Puerta Principal.', 'To the Front Gate.')])
scene('22', 'A', '#33557f', 'you are at the front gate of the lonely mountain',
 ('La Montaña Solitaria', 'Blanca, enorme y quieta, con un cuervo dando vueltas. Si el dragón aparece aquí y te amenaza, no corras: necesitas que Bardo esté delante, y Bardo está dentro, un paso más al norte. Cada turno cuenta; entra.'),
 ('The Lonely Mountain', 'White, huge and still, with a raven circling above. If the dragon appears here and threatens you, do not run: you need Bard at your side, and Bard is inside, one step further north. Every turn counts; go in.'),
 [('NORTH', 'A los salones donde duerme el dragón.', 'Into the halls where the dragon sleeps.')])
scene('20', 'D', '#c39114', 'you are in the halls where the dragon sleeps',
 ('Los salones del tesoro', 'Columnas a un lado, y al otro más oro del que cabe en una canción de Thorin. Entre las monedas está lo que has venido a buscar: <span class="scr">the valuable treasure</span>.<br><br>Pero no estás solo. El dragón rojo y dorado entra detrás de ti y anuncia que esta vez te ha fallado la astucia. No es una frase hecha: al turno siguiente puede quemarte.<br><br>Por eso has traído a Bardo desde el lago, puerta a puerta. Tiene una flecha y no va a necesitar otra. Díselo en cuanto veas al dragón. Si contesta que no, vuelve a decírselo, y procura que no te tiemble la voz.'),
 ('The halls of treasure', 'Columns on one side, and on the other more gold than fits in one of Thorin’s songs. Among the coins is what you came for: <span class="scr">the valuable treasure</span>.<br><br>But you are not alone. The red golden dragon comes in behind you and announces that this time your cunning has failed. It is no figure of speech: on the next turn he may burn you.<br><br>This is why you brought Bard all the way from the lake, door by door. He has one arrow and will not need another. Tell him the moment you see the dragon. If he says no, tell him again, and try to keep your voice steady.'),
 [('SAY TO BARD "SHOOT DRAGON"', 'En cuanto el dragón esté en la sala. Repite hasta <span class="scr">the dragon is dead</span>.', 'As soon as the dragon is in the hall. Repeat until <span class="scr">the dragon is dead</span>.'),
  ('TAKE TREASURE', 'Es tuyo. Falta llevarlo a casa.', 'It is yours. Now to get it home.'), (SAVE, '', ''), ('EAST', 'Una última curiosidad, antes de volver.', 'One last curiosity before you leave.')],
 ('Si entras y el dragón aún no ha llegado, escribe WAIT. Bardo solo puede disparar a lo que ve.',
  'If you go in and the dragon has not arrived yet, type WAIT. Bard can only shoot what he can see.'))
scene('06', 'A', '#2f6a2c', 'you are in a smooth straight passage',
 ('El pasadizo recto y liso', 'Un túnel verde, forrado de musgo y raíces, que lleva a la puerta secreta de la Montaña. Hay quien entra por aquí, con la llave de Thráin. Tú ya tienes el tesoro, así que basta con asomarse y emprender el regreso.'),
 ('The smooth straight passage', 'A green tunnel, lined with moss and roots, that leads to the Mountain’s secret door. Some come in this way, using Thrain’s key. You already have the treasure, so it is enough to look in and set off for home.'),
 [('EAST', 'Sí, EAST otra vez: devuelve a los salones.', 'Yes, EAST again: it leads back to the halls.'), ('SOUTH · SOUTH · SOUTH', 'Puerta, Valle, Desolación.', 'Gate, Dale, Desolation.'),
  ('DOWN', 'Al río.', 'To the river.'), ('SOUTH', 'Al Lago Largo.', 'To the Long Lake.'), (SAVE, 'Viene el tramo más traicionero.', 'The most treacherous stretch comes next.')])
scene('19', 'F', '#2d6f9c', 'you are at the running river',
 ('El río que corre', 'Agua fría, piedras doradas, el ruido de una cascada. Dan ganas de quedarse, pero entre este rincón y tu casa hay un bosque con ojos.<br><br>El camino del bosque es el último acertijo, y el más injusto si nadie te lo explica. En cuanto entres, unos ojos pálidos se clavarán en ti. Si sales demasiado pronto, algo cae de las ramas; si tardas demasiado, también. La salida es contar: en el segundo tramo, cuando los ojos te hayan mirado <b>exactamente tres veces</b>, ve al oeste.<br><br>Guarda el anillo justo antes de salir. Si dejara de hacer efecto en ese preciso turno, los ojos te atraparían.<br><br>Después, todo es cuesta abajo y conocido: la Puerta, Beorn, el Gran Río, las montañas, Rivendel, dos estatuas de piedra y, al fin, una puerta verde.'),
 ('The running river', 'Cold water, golden stones, the noise of a waterfall. It is tempting to stay, but between this corner and your house lies a forest with eyes.<br><br>The forest road is the last riddle, and the unfairest if nobody explains it. As soon as you enter, pale eyes will fix on you. Leave too soon and something drops from the branches; leave too late and it does so too. The answer is to count: on the second stretch, when the eyes have stared at you <b>exactly three times</b>, go west.<br><br>Take the ring off just before you leave. Were it to wear off on that precise turn, the eyes would have you.<br><br>After that it is all downhill and familiar: the Gate, Beorn, the Great River, the mountains, Rivendell, two stone statues and, at last, a green door.'),
 [('WEAR RING', 'En el Lago Largo: los elfos vigilan.', 'At the Long Lake: the elves are watching.'),
  ('SOUTH · SOUTH', 'Por la cascada hasta esta lámina.', 'Past the waterfall to this plate.'), ('WEAR RING', '', ''),
  ('WEST · WEST', 'Al bosque, sin parar. Los ojos te miran al llegar: una.', 'Into the forest without stopping. The eyes stare as you arrive: one.'),
  ('WAIT', 'Dos.', 'Two.'), ('TAKE OFF RING', 'Tres. Si no lo llevabas puesto no cuenta como turno: escribe WAIT.', 'Three. If you were not wearing it, no turn passes: type WAIT instead.'),
  ('WEST', 'Ahora. A salvo.', 'Now. Safe.'),
  ('NORTH · WEST · NORTH', 'Puerta del Bosque, Beorn, Gran Río.', 'Forest Gate, Beorn, Great River.'), ('SW', 'Atajo a las Montañas Nubladas.', 'Short cut to the Misty Mountains.'),
  ('WEST · WEST', 'Rivendel y el claro.', 'Rivendell and the clearing.'), ('SW', 'Las Tierras Solitarias.', 'The Lonelands.'), ('OPEN DOOR', '', ''), ('WEST', 'Estás en casa.', 'You are home.')],
 None)

EPILOGUE = {
'es': ('De vuelta a casa', 'El recibidor está como lo dejaste. La alfombra, los cuadros, el cofre vacío junto a la pared. Has dormido entre trasgos, te ha llevado en brazos un enano, has navegado en un tonel y has visto morir a un dragón. Solo queda un gesto, y es de los pequeños.',
   [('OPEN CHEST', 'La tapa pesa menos que al salir.'), ('PUT TREASURE IN CHEST', 'Y ya está.')],
   'Una multitud de enanos, hobbits y elfos te saca en hombros hacia el crepúsculo. Gandalf va delante, y por una vez no pregunta qué es eso.', 'Fin'),
'en': ('Home again', 'The hall is just as you left it. The rug, the pictures, the empty chest against the wall. You have slept among goblins, been carried in the arms of a dwarf, sailed in the company of a barrel and watched a dragon die. One gesture remains, and it is a small one.',
   [('OPEN CHEST', 'The lid is lighter than when you left.'), ('PUT TREASURE IN CHEST', 'And that is that.')],
   'A crowd of dwarves, hobbits and elves carries you off into the sunset. Gandalf leads the way, and for once he does not ask what it is.', 'The End'),
}

SHEET = {'es': ('Todo el viaje en dos páginas', 'Para tener junto al teclado. El asterisco * significa «repite hasta que ocurra»; los detalles, en cada lámina.'),
         'en': ('The whole journey on two pages', 'To keep beside the keyboard. An asterisk * means “repeat until it happens”; each plate has the details.')}
SHEET_ROWS = [
 (1,'OPEN DOOR, EAST'),(2,'EAST'),(3,'NORTH'),(4,'WAIT*, SOUTH'),(5,'TAKE LARGE KEY, NORTH, UNLOCK DOOR, OPEN DOOR, NORTH'),
 (6,'TAKE SWORD, TAKE ROPE, SOUTH, SOUTH, SE, SAY TO ELROND "READ MAP"*, EAST, EAST'),(7,'NORTH, WAIT*'),
 (8,'WAIT*, SAY TO THORIN "OPEN WINDOW", SAY TO THORIN "CARRY ME"*, SAY TO THORIN "WEST"*, SW'),
 (9,'DOWN, NORTH, SE, EAST, TAKE RING, WEAR RING, NORTH, SE, WEST, WEAR RING, NORTH, DOWN, SOUTH, WEAR RING, WEST, EAST, UP, EAST, EAST, OPEN CURTAIN, OPEN CUPBOARD, TAKE FOOD, EAT FOOD, NORTH'),
 (10,'EAST'),(11,'EAST'),(12,'EAST, THROW ROPE ACROSS RIVER*, PULL ROPE, CLIMB INTO BOAT, CLIMB OUT, EAST, BREAK WEB*, NE'),
 (13,'BREAK WEB*, NORTH'),(14,'WEAR RING, EXAMINE DOOR, WAIT*, NE, WEAR RING, WAIT*, EAST'),(15,'WAIT*, WEAR RING, SW'),
 (16,'WEAR RING, WAIT*, JUMP ONTO BARREL, EAST'),(17,'SAY TO BARD "WEST"*, WEST, SAY TO BARD "NORTH"*, NORTH, SAY TO BARD "UP"*, UP'),
 (18,'SAY TO BARD "NORTH"*, NORTH'),(19,'NORTH'),(20,'NORTH'),(21,'SAY TO BARD "SHOOT DRAGON"*, TAKE TREASURE, EAST'),
 (22,'EAST, SOUTH, SOUTH, SOUTH, DOWN, SOUTH'),
 (23,'WEAR RING, SOUTH, SOUTH, WEAR RING, WEST, WEST, WAIT, TAKE OFF RING, WEST, NORTH, WEST, NORTH, SW, WEST, WEST, SW, OPEN DOOR, WEST, OPEN CHEST, PUT TREASURE IN CHEST')]

GALLERY = {'es': ('De la acuarela al píxel', 'Un Sinclair QL en modo 8 enseña ocho colores planos, sin término medio. Para que las acuarelas cupieran en su pantalla se redujeron a 256 × 128 puntos, y los tonos que faltan se fingen mezclando puntos vecinos. De cerca es ruido; a un brazo de distancia vuelve a ser un cuadro.'),
           'en': ('From watercolour to pixel', 'A Sinclair QL in mode 8 shows eight flat colours and nothing in between. To fit its screen the watercolours were reduced to 256 × 128 pixels, and the missing shades are faked by mixing neighbouring dots. Up close it is noise; at arm’s length it is a painting again.')}

TROUBLE = {'es': ('Cuando algo se tuerce', [
  ('Thorin ha saltado por la ventana sin mí.', 'Escribe WAIT: volverá a aparecer enseguida. La próxima vez, no le mandes al oeste hasta leer que te lleva.'),
  ('Un trasgo me mata de un golpe.', 'Mala suerte, no mal juego. LOAD. Comer (EAT LUNCH, EAT FOOD) devuelve fuerzas.'),
  ('No encuentro el anillo donde debería.', 'Mira el INVENTORY. Si no lo tienes, lo lleva Gollum: KILL GOLLUM WITH SWORD y TAKE RING.'),
  ('La puerta mágica no se abre.', 'Solo avisa a quien es invisible. WEAR RING, EXAMINE DOOR y WAIT, sin dejar turnos entre medias.'),
  ('Nadie abre la puerta roja.', 'Si estás en los salones, WEAR RING y SOUTH. Si estás en la mazmorra y no viene nadie en mucho tiempo, LOAD: algo le ha pasado al mayordomo.'),
  ('Un elfo me captura a la vuelta, con el tesoro.', 'Si fue junto al río, sal como en la lámina 15 y vuelve a saltar sobre un barril. Si fue dentro del bosque, los ojos te alcanzarán igual: LOAD.'),
  ('El dragón me quema mientras Bardo se lo piensa.', 'Ocurre. Para eso guardaste en Valle.'),
 ]), 'en': ('When things go wrong', [
  ('Thorin has gone through the window without me.', 'Type WAIT: he will soon reappear. Next time, do not send him west until you read that he carries you.'),
  ('A goblin kills me with one blow.', 'Bad luck, not bad play. LOAD. Eating (EAT LUNCH, EAT FOOD) restores strength.'),
  ('The ring is not where it should be.', 'Check your INVENTORY. If you do not have it, Gollum does: KILL GOLLUM WITH SWORD, then TAKE RING.'),
  ('The magic door will not open.', 'It only warns those who are invisible. WEAR RING, EXAMINE DOOR and WAIT, with no turns in between.'),
  ('Nobody opens the red door.', 'If you are in the great halls, WEAR RING and SOUTH. If you are in the dungeon and nobody comes for a very long time, LOAD: something has happened to the butler.'),
  ('An elf captures me on the way home, with the treasure.', 'If it was beside the river, escape as in plate 15 and jump onto another barrel. If it was inside the forest, the eyes will reach you all the same: LOAD.'),
  ('The dragon burns me while Bard thinks it over.', 'It happens. That is why you saved in Dale.'),
 ])}

CREDITS = {'es': ('Créditos y fuentes', [
  '<i>The Hobbit</i> (1982) fue escrito por Philip Mitchell y Veronika Megler, con Alfred Milgrom y Stuart Ritchie, en Beam Software, y publicado por Melbourne House. Está basado en la novela de J. R. R. Tolkien.',
  'La ruta de este libro es propia. Se comprobó jugando la versión 1.2 para ZX Spectrum con un programa que seguía estas mismas instrucciones. %STATS%',
  'Para prepararla se consultaron <i>A Guide to Playing The Hobbit</i>, de David Elkan (Melbourne House), la solución de Sophie Cheshire (2001) y el desensamblado comentado del juego de pobtastic.']),
 'en': ('Credits and sources', [
  '<i>The Hobbit</i> (1982) was written by Philip Mitchell and Veronika Megler, with Alfred Milgrom and Stuart Ritchie, at Beam Software, and published by Melbourne House. It is based on the novel by J. R. R. Tolkien.',
  'The route in this book is its own. It was checked by playing version 1.2 for the ZX Spectrum with a program that followed these same instructions. %STATS%',
  'It was prepared with the help of <i>A Guide to Playing The Hobbit</i> by David Elkan (Melbourne House), Sophie Cheshire’s walkthrough (2001) and pobtastic’s annotated disassembly of the game.'])}

COPY = {'es': dict(rows=[('Texto y edición','Opus Five Six'),('Ilustraciones','Nano Banana Three Zero'),('Edición','Alvaro Alea'),('ISBN','NaN'),
   ('Distribuido bajo','%CC% CC BY-NC-ND 4.0'),('Licencia','Atribución/Reconocimiento-NoComercial-SinDerivados 4.0 Internacional')], c='© 2026 Alvaro Alea. ', rights='Algunos derechos reservados.',
   disc='Libro no oficial. <i>The Hobbit</i> y sus personajes pertenecen a sus respectivos titulares, que no han participado en esta obra ni la respaldan.'),
 'en': dict(rows=[('Text and design','Opus Five Six'),('Illustrations','Nano Banana Three Zero'),('Editor','Alvaro Alea'),('ISBN','NaN'),
   ('Distributed under','%CC% CC BY-NC-ND 4.0'),('Licence','Attribution-NonCommercial-NoDerivatives 4.0 International')], c='© 2026 Alvaro Alea. ', rights='Some rights reserved.',
   disc='An unofficial book. <i>The Hobbit</i> and its characters belong to their respective owners, who have not taken part in this work and do not endorse it.')}
