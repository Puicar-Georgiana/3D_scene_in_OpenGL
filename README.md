Scenă 3D Interactivă OpenGL
Descriere
Acest proiect realizează o scenă 3D interactivă folosind API-ul OpenGL, cu obiecte statice și dinamice, efecte vizuale și iluminare avansată. Utilizatorul poate naviga liber, activa cicluri zi/noapte, vizualiza umbre dinamice, folosi efecte de ploaie și ceață, și urmări obiecte animate, precum un balon cu aer cald.
Caracteristici principale
•	Sistem de navigare liberă a camerei (W/A/S/D, E/R, mouse și săgeți)
•	Iluminare avansată: direcțională, punctiformă, spotlight cu Shadow Mapping
•	Efecte atmosferice: ceață volumetrică și ploaie cu particule
•	Animații dinamice: balon cu traiectorie elicoidală, tur automat al camerei
•	Skybox dinamic: cicluri zi/noapte
•	Moduri de vizualizare: solid, wireframe, point
•	Debug și vizualizare: harta de adâncime, poziția camerei
Controlul aplicației
Tastă	Funcție
W/A/S/D	Mișcare cameră
E/R	Sus/Jos
Mouse	Orientare cameră
TAB	Toggle captură mouse
N	Toggle zi/noapte
F	Toggle ceață
L	Toggle lumini punctiforme
1	Wireframe
2	Point mode
3	Solid mode
0	Start/Stop tur automat
M	Vizualizare depth map
P	Toggle ploaie
5/6	Rotație lumină direcțională
7/8	Modificare densitate ceață
H	Toggle faruri Jeep
Implementare
•	Pipeline modern OpenGL cu shader-e pentru iluminare, umbre și efecte vizuale
•	Modele 3D exportate din Blender (.obj) și gestionate prin clasa Model3D
•	Structuri de date pentru particule ploaie și waypoint-uri tur automat
•	Ierarhie de clase modulară: Window, Shader, Camera, Model3D, Skybox

