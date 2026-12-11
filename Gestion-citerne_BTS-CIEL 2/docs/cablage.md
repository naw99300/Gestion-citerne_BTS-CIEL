# Guide de câblage

Carte : **ESP32-S3-DevKitC-1** (simulée sur [Mokxi](https://mokxi.com)).

## Tableau des broches

| Composant | Broche du composant | GPIO ESP32-S3 | Remarque |
|---|---|---|---|
| Capteur de niveau 1 (interrupteur) | signal | **1** | autre borne au GND, `INPUT_PULLUP` |
| Capteur de niveau 2 (interrupteur) | signal | **37** | autre borne au GND, `INPUT_PULLUP` |
| Capteur de niveau 3 (interrupteur) | signal | **21** | autre borne au GND, `INPUT_PULLUP` |
| Relais 1 | IN (signal) | **8** | module « trigger high » |
| Relais 2 | IN (signal) | **3** | module « trigger high » |
| LED (via résistance) + buzzer | signal | **5** | même broche pour les deux |
| Écran LCD I2C | SDA | **13** | adresse `0x27` |
| Écran LCD I2C | SCL | **14** | |
| Écran LCD I2C | VCC / GND | 5V / GND | |

## Alimentation des modules relais

| Module relais | Borne | Branché sur |
|---|---|---|
| Relais 1 et 2 | VCC | rail + (5 V) |
| Relais 1 et 2 | GND | rail − (GND) |

## Circuit de puissance des pompes (point important)

Un relais est un interrupteur : il ne fournit aucune tension, il laisse seulement passer
celle qui arrive sur sa borne **COM**.

| Élément | Branchement |
|---|---|
| Borne **COM** des relais 1 et 2 (reliées entre elles par le fil rose) | **rail + (5 V)** |
| Borne **NO** du relais 1 | fil + de la pompe 1 |
| Borne **NO** du relais 2 | fil + de la pompe 2 |
| Fil − des pompes | rail − (GND) |

```mermaid
flowchart LR
    A["Rail + (5 V)"] --> B["COM"]
    B -->|"relais fermé"| C["NO"]
    C --> D["Pompe"]
    D --> E["GND (-)"]
```

> **Erreur fréquente** : relier seulement les deux bornes COM entre elles sans les connecter
> à une source d'alimentation. Les relais claquent (la LED du module s'allume) mais les
> pompes ne tournent pas.

## Branchements communs

Toutes les masses (ESP32, relais, pompes, LCD, capteurs) doivent être reliées ensemble.

## Points d'attention sur les broches

- **GPIO 3** est une broche de *strapping* de l'ESP32-S3 : ça fonctionne ici, mais évitez
  de la forcer à un niveau au démarrage.
- **GPIO 37** est réservé à la PSRAM sur certains modules (ESP32-S3-WROOM-1 avec PSRAM
  octale). Sur une carte réelle, vérifiez la disponibilité ou choisissez une autre broche.
