# Télécommande à gestes pour CarPlay

L'idée c'est simple : changer de musique dans la voiture juste en bougeant la main, sans toucher l'écran.

Je penche la main à droite → musique suivante.
Je penche la main à gauche → musique précédente.

## Comment ça marche

J'utilise un petit capteur de mouvement (MPU6050) branché sur une carte ESP32.
Le capteur sent quand je penche la main, l'ESP32 comprend le geste, et après il enverra la commande à mon iPhone en Bluetooth. CarPlay suit ce que joue l'iPhone, donc ça change la musique direct.

## Où j'en suis

- ✅ Le capteur marche (testé sur Wokwi)
- ✅ Il reconnaît droite et gauche
- ✅ Un geste = une seule musique (avant ça en sautait 10 d'un coup 😅)
- ⏳ J'attends le vrai matériel, je dois souder la carte
- 🔜 Connecter en Bluetooth à l'iPhone
- 🔜 Le mettre dans un petit boîtier pour la voiture

Simulation : https://wokwi.com/projects/483841318123101185

## Le matos

- Une carte XIAO ESP32-C3
- Un capteur MPU6050
- Des câbles
- Un fer à souder

## Le code

Il est ici : [firmware/gestes/gestes.ino](firmware/gestes/gestes.ino)

## Et après

C'est mon premier vrai projet, après je veux faire un capteur de mouvement pour aider les gens en rééducation.
