# Télécommande à gestes pour CarPlay

L'idée c'est simple : changer de musique dans la voiture juste en bougeant la main, sans toucher l'écran.

Je penche la main à droite → musique suivante.
Je penche la main à gauche → musique précédente.

<img src="media/demo.gif" width="300" alt="Démo : je penche le capteur et ça affiche musique suivante / précédente">

🎥 Vidéos : [la démo](media/demo.mp4) · [le montage](media/montage.mp4)

## Comment ça marche

J'utilise un petit capteur de mouvement (MPU6050) branché sur une carte XIAO ESP32-C3.
Le capteur sent quand je penche la main, la carte comprend le geste, et après elle enverra la commande à mon iPhone en Bluetooth. CarPlay suit ce que joue l'iPhone, donc ça change la musique direct.

## Où j'en suis

- ✅ Le capteur marche sur Wokwi (simulation)
- ✅ Il reconnaît droite et gauche
- ✅ Un geste = une seule musique (avant ça en sautait 10 d'un coup 😅)
- ✅ J'ai soudé la carte moi-même (première soudure de ma vie)
- ✅ Ça marche en vrai sur la carte avec le vrai capteur
- 🔜 Connecter en Bluetooth à l'iPhone
- 🔜 Le mettre dans un petit boîtier pour la voiture

Simulation : https://wokwi.com/projects/483841318123101185

## Le branchement

<img src="media/montage.jpg" width="300" alt="Le montage branché"> <img src="media/cablage.jpg" width="300" alt="Le câblage">

| Capteur MPU6050 | Carte XIAO ESP32-C3 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | D10 |
| SCL | D5 |

Normalement le SDA va sur D4, mais pendant la soudure j'ai mis trop d'étain et D4 s'est retrouvée collée au GND. Du coup j'ai juste mis le SDA sur D10 et changé une ligne dans le code. Sur l'ESP32-C3 on peut mettre le I2C sur presque n'importe quelle broche, c'est pratique.

## Les galères (et comment je les ai réglées)

<img src="media/soudures.jpg" width="300" alt="Mes soudures"> <img src="media/carte-xiao.jpg" width="300" alt="La carte XIAO branchée">

Mes soudures sont pas parfaites, mais ça marche 😄

- **Pont d'étain entre plusieurs broches** → je l'ai enlevé avec la pointe du fer bien propre.
- **Le PC voyait pas la carte du tout** → c'était le câble, il faisait que charger. Avec le câble de ma calculatrice NumWorks ça a marché direct.
- **"MPU6050 introuvable"** → j'ai fait un petit code de test pour lire les broches : D4 valait 0 au lieu de 1, donc elle était collée au GND. J'ai changé de broche.

## Le matos

- Une carte XIAO ESP32-C3
- Un capteur MPU6050
- Des câbles femelle-femelle
- Un fer à souder + de l'étain

## Le code

- [firmware/gestes/gestes.ino](firmware/gestes/gestes.ino) : la télécommande, sur la vraie carte
- [firmware/test_mpu6050/test_mpu6050.ino](firmware/test_mpu6050/test_mpu6050.ino) : pour tester le capteur (affiche X, Y, Z)
- [firmware/wokwi/gestes_wokwi.ino](firmware/wokwi/gestes_wokwi.ino) : la version pour la simulation Wokwi

## Et après

C'est mon premier vrai projet, après je veux faire un capteur de mouvement pour aider les gens en rééducation.
