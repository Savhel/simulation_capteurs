# Simulation de capteurs concurrents

## Compilation
```bash
g++ -std=c++20 -pthread src/main.cpp -o simulation
```

## Exécution
```bash
./simulation [options]
```
Options disponibles :
- `--sensors N` : fixer le nombre de capteurs (défaut 3).
- `--min-ms X` / `--max-ms Y` : bornes de l’intervalle d’émission aléatoire (ms).
- `--switch-ms T` : durée avant passage à la politique « temps virtuel ».
- `--idle-ms X` : délai d’inactivité déclenchant le retour à la politique initiale et la remise à zéro des temps virtuels.
- `--mode bounded|dynamic` : choisir entre file à taille fixe ou dynamique (défaut : `bounded`).
- `--capacity C` : taille maximale de la file en mode borné.
- `--process-ms X` : temps de traitement simulé côté serveur (ms) pour générer de l'attente.

Arrêter la simulation en appuyant sur `Entrée`. Chaque capteur tourne sur son propre thread, le serveur consomme la file protégée par mutex/condition_variable et la politique de priorité commute automatiquement suivant les durées demandées.

## Architecture et synchronisation
- Threads : un par capteur (production de requêtes), un serveur (consommation), un pour l’affichage périodique des statistiques.
- File protégée : `Scheduler` encapsule un mutex + `condition_variable` pour sérialiser `enqueue`/`take` et endormir le serveur quand la file est vide.
- Politiques de priorité :
  - **Priority** (par défaut) : tri par ordre d’arrivée, priorité décroissante en cas d’arrivée identique, puis ordre interne.
  - **VirtualTime** (après `--switch-ms`) : tri par temps virtuel le plus petit (temps accumulé entre deux envois par capteur), puis arrivée/ordre interne.
  - Retour automatique à **Priority** après inactivité `--idle-ms`, avec remise à zéro des temps virtuels et re-tri de la file.
- Modes de file : **bounded** rejette les requêtes au-delà de `--capacity` et compte les refus ; **dynamic** laisse la file grandir.
- Stats : chaque capteur comptabilise produit/enfilé/rejeté/traité ; un mutex protège les mises à jour.

## Pour vérifier la synchro
Lancer `./simulation --mode bounded --capacity 2 --switch-ms 10000 --idle-ms 5000` et observer :
- Les logs serveur montrent l’attente par requête et le changement de politique (`[SCHEDULER] Passage ...` / `Retour ...`).
- Les stats toutes les 4 s affichent les compteurs produits/file/rejetés/traités, témoignant des rejets lorsque la file bornée est pleine.
