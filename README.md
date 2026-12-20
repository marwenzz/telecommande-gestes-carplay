# 🚗 Télécommande à gestes pour CarPlay

Changer de musique en voiture **d'un simple geste de la main**, sans toucher l'écran.

Un petit boîtier (ESP32-C3 + accéléromètre MPU6050) détecte les mouvements de la main
et envoie les commandes « piste suivante / précédente » à l'iPhone en Bluetooth.
CarPlay suit automatiquement ce que joue l'iPhone.

```
Main → MPU6050 --(I2C)--> ESP32-C3 --(Bluetooth)--> iPhone → CarPlay
```

## État du projet

| Étape | Statut |
|---|---|
| 1. Lire l'accéléromètre (simulation Wokwi) | ✅ |
| 2. Détecter les gestes droite / gauche | ✅ |
| 3. Un geste = une seule action (variable mémoire) | ✅ |
| 4. Passer sur la vraie carte (XIAO ESP32-C3) + soudure | ⏳ matériel commandé |
| 5. Envoyer les commandes à l'iPhone (clavier Bluetooth, touches média) | 🔜 |
| 6. Boîtier, alimentation dans la voiture | 🔜 |

🔗 Simulation Wokwi : https://wokwi.com/projects/483841318123101185

## Les gestes

| Geste | Valeur de X | Action |
|---|---|---|
| Main penchée à droite | X > 5 m/s² | Musique suivante |
| Main penchée à gauche | X < −5 m/s² | Musique précédente |
| Main au centre | entre −5 et 5 | prêt pour un nouveau geste |

## Matériel

| Composant | Rôle |
|---|---|
| Seeed XIAO ESP32-C3 | Microcontrôleur avec Bluetooth intégré (le « cerveau ») |
| Module MPU6050 (Joy-It SEN-MPU6050) | Accéléromètre + gyroscope 6 axes (les « yeux ») |
| Câbles Dupont femelle-femelle | Connexions |
| Fer à souder + étain | Souder les broches de la carte |

## Câblage (simulation Wokwi, ESP32-C3)

| MPU6050 | ESP32-C3 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 8 |
| SCL | GPIO 9 |

> Sur la vraie XIAO ESP32-C3, les broches SDA/SCL sont différentes : le câblage sera mis à jour à l'étape 4.

Bibliothèque Arduino : **Adafruit MPU6050**.

## Comment ça marche

1. Posé à plat, l'accéléromètre ressent la gravité sur l'axe Z (≈ 9,8 m/s²).
2. Quand on penche la main, la gravité se répartit sur l'axe X : positive à droite, négative à gauche.
3. Des **seuils** (`> 5` et `< -5`) transforment cette mesure en geste.
4. Une **variable mémoire** (`bool pret`) évite de sauter 10 chansons si on garde la main penchée :
   le code attend que la main revienne au centre avant d'accepter un nouveau geste.

## Code

[`firmware/gestes/gestes.ino`](firmware/gestes/gestes.ino)

## Ce que j'ai appris
- Accéléromètre 3 axes et gravité
- Bus I2C (SDA/SCL)
- Seuils, opérateur `&&`, `=` vs `==`
- Variable mémoire (`bool`) pour gérer un état
- Simulation sur Wokwi avant d'avoir le matériel

## Suite
Ce projet est la première brique d'un projet plus ambitieux : un **capteur de mouvement portable pour la rééducation**.

---
Auteur : Marwen Chbiki — projet d'apprentissage électronique embarquée / robotique.
