# Surveillance de niveaux d'eau avec pompes automatiques (ESP32-S3)

Projet d'arrosage / gestion de niveaux d'eau basé sur un **ESP32-S3**. Trois capteurs de
niveau déterminent un niveau d'alerte (1, 2 ou critique). Selon ce niveau, le système
active une ou deux pompes, affiche l'état sur un écran LCD I2C et déclenche une alarme
(LED clignotante + buzzer) en cas de niveau critique.

![Schéma de câblage](docs/images/schema.png)

> Projet conçu et testé en simulation sur [Mokxi](https://mokxi.com), un simulateur électronique qui fonctionne dans le navigateur.

---

## Fonctionnalités

- Lecture de 3 capteurs de niveau (simulés par des interrupteurs à glissière)
- Gestion de 2 pompes via 2 modules relais
- Affichage de l'état sur un écran LCD I2C
- Alarme visuelle (LED qui clignote une fois par seconde) et sonore (buzzer) en niveau critique
- Code non bloquant (clignotement géré avec `millis()`)

## Logique de fonctionnement

Le système compte le **nombre de seuils atteints** (peu importe lesquels).

| Seuils atteints | Affichage LCD | Pompe 1 | Pompe 2 | LED + buzzer |
|:---:|---|:---:|:---:|:---:|
| 0 | `NIVEAU NORMAL` | OFF | OFF | OFF |
| 1 | `NIVEAU 1` | ON | OFF | OFF |
| 2 | `NIVEAU 2` | ON | ON | OFF |
| 3 | `NIVEAU CRITIQUE` | ON | ON | clignote (1 Hz) |

```mermaid
flowchart TD
    A["Lire les 3 capteurs"] --> B{"Nombre de seuils atteints"}
    B -->|0| C["NIVEAU NORMAL : tout éteint"]
    B -->|1| D["NIVEAU 1 : pompe 1"]
    B -->|2| E["NIVEAU 2 : pompes 1 et 2"]
    B -->|3| F["NIVEAU CRITIQUE : pompes 1 et 2 + LED + buzzer"]
    C --> A
    D --> A
    E --> A
    F --> A
```

## Matériel

| Quantité | Composant |
|:---:|---|
| 1 | ESP32-S3-DevKitC-1 |
| 3 | Capteurs de niveau d'eau (interrupteurs à glissière en simulation) |
| 2 | Modules relais 5 V « trigger high » |
| 2 | Pompes à eau (5 V en simulation) |
| 1 | Écran LCD I2C (adresse `0x27`) |
| 1 | LED rouge + résistance (220 Ω à 330 Ω) |
| 1 | Buzzer |
| 2 | Plaques d'essai + fils |

## Brochage

| Composant | GPIO |
|---|:---:|
| Capteur de niveau 1 / 2 / 3 | 1 / 37 / 21 |
| Relais 1 / 2 (pompes) | 8 / 3 |
| LED + buzzer | 5 |
| LCD SDA / SCL | 13 / 14 |

Le détail complet (alimentation, circuit des pompes, points d'attention) est dans
[`docs/cablage.md`](docs/cablage.md).

## Structure du dépôt

```
.
├── src/niveaux_eau/niveaux_eau.ino   # programme principal
├── examples/test_cablage/            # programme de test du câblage
├── docs/
│   ├── cablage.md                    # guide de câblage détaillé
│   └── images/                       # captures d'écran
├── LICENSE
└── README.md
```

## Installation

### Sur Mokxi

1. Créez un projet avec une carte **ESP32-S3** et reproduisez le schéma (voir `docs/cablage.md`).
2. Copiez le contenu de `src/niveaux_eau/niveaux_eau.ino` dans l'éditeur de code.
3. Vérifiez que la bibliothèque **LiquidCrystal I2C** est disponible dans le projet (ajoutez-la si besoin, selon l'interface de Mokxi).
4. Lancez la simulation.

### Sur Arduino IDE

1. Installez le support ESP32 (gestionnaire de cartes, package **esp32** d'Espressif).
2. Installez la bibliothèque **LiquidCrystal I2C** (Frank de Brabander) via le gestionnaire de bibliothèques.
3. Sélectionnez la carte **ESP32S3 Dev Module**.
4. Ouvrez `src/niveaux_eau/niveaux_eau.ino`, puis téléversez.

## Tester le câblage

Le dossier `examples/test_cablage/` contient un programme simple qui active chaque
sortie avec l'interrupteur correspondant (interrupteur 1 → pompe 1, 2 → pompe 2,
3 → LED + buzzer). Utilisez-le pour valider votre montage avant le programme principal.

## Dépannage

| Symptôme | Cause probable | Solution |
|---|---|---|
| La LED du relais s'allume mais la pompe ne démarre pas | La borne **COM** du relais n'est reliée à aucune alimentation | Relier COM au rail + (voir `docs/cablage.md`) |
| L'écran LCD reste noir ou vide | Mauvaise adresse I2C ou SDA/SCL inversés | Vérifier `0x27`, SDA = 13, SCL = 14 |
| Texte tronqué sur l'écran | Écran 20x4 au lieu de 16x2 | Remplacer `LiquidCrystal_I2C lcd(0x27, 16, 2)` par `(0x27, 20, 4)` |
| La LED et le buzzer s'activent ensemble | Ils partagent le GPIO 5 | Utiliser deux broches distinctes |
| Un niveau ne se déclenche pas | Interrupteur mal relié au GND | Vérifier le câblage (logique `INPUT_PULLUP`, actif à l'état bas) |

## Passage à un montage réel

- **Alimentation des pompes** : ne pas les alimenter par le 5 V de l'ESP32. Utiliser une alimentation externe adaptée, branchée sur les bornes COM, avec sa **masse reliée** à celle de l'ESP32.
- **Capteurs de niveau** : remplacer les interrupteurs par des flotteurs ou des capteurs de niveau, câblés entre la broche et le GND.
- **Rebonds** : ajouter un anti-rebond logiciel si les capteurs sont instables.
- **Sécurité** : prévoir une protection contre la marche à sec ou le débordement (pompe coupée au bout d'un délai maximal).
- **Broches** : vérifier la disponibilité des GPIO 3 et 37 selon votre module (voir `docs/cablage.md`).

## Pistes d'amélioration

- Séparer la LED et le buzzer sur deux GPIO
- Anti-rebond et temporisation avant arrêt des pompes
- Seuils réglables et capteurs analogiques
- Notifications Wi-Fi (MQTT, Telegram, etc.)
- Enregistrement des événements

## Licence

Distribué sous licence MIT. Voir le fichier [`LICENSE`](LICENSE).
