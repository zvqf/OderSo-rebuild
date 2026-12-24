#include "HiveMapAvoider.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <cctype>
#include <cstdint>
#include "../core/ModuleManager.h"
#include "HiveUtils.h"

HiveMapAvoider::HiveMapAvoider() : Module(0, Category::Category3, XS("Avoids maps on hive (sends to hub, requeue afterwards is optional)")) {
    addBool(XS("Requeue"), XS("Requeues after going to the hub"), &requeue, false);
    addInt(XS("Requeue delay"), XS("Delay in ticks before requeueing"), &requeueDelay, 30, 20, 100);
    game.add(XS("SkyWars"), 0).add(XS("Sky-Kits"), 1).add(XS("BedWars"), 2).add(XS("SurvivalGames"), 3).add(XS("MurderMystery"), 4).add(XS("Deathrun"), 5).add(XS("Block-Drop"), 6).add(XS("CTF"), 7).add(XS("Bridge"), 8).add(XS("Ground"), 9).add(XS("Gravity"), 10).add(XS("Hide"), 11);
    addEnum(XS("Game"), XS("The game to play"), &game, 0);
    teamsize.add(XS("Solo"), 0).add(XS("Duo"), 1).add(XS("Squad"), 2).add(XS("Mega"), 3).add(XS("Royale"), 4);
    addEnum(XS("TeamSize"), XS("The size of the team"), &teamsize, 0);
    addBool(XS("Snowballance"), XS(""), &snowballance, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Balance"), XS(""), &balance, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Baroque"), XS(""), &baroque, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Crypt"), XS(""), &crypt, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Europa"), XS(""), &europa, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Gingerbread Town"), XS(""), &gingerbreadTown, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Grove"), XS(""), &grove, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Ivory"), XS(""), &ivory, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Monastery"), XS(""), &monastery, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Ice Pillars"), XS(""), &icePillars, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Pillars"), XS(""), &pillars, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Turmoil"), XS(""), &turmoil, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Village"), XS(""), &village, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Violet Keep"), XS(""), &violetKeep, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Volcano"), XS(""), &volcano, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Wild Wood"), XS(""), &wildWood, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Woodpine"), XS(""), &woodpine, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 0; });
    addBool(XS("Anora"), XS(""), &anora, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Burgundy"), XS(""), &burgundy, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Cabin"), XS(""), &cabin, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Frio"), XS(""), &frio, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Calor"), XS(""), &calor, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Capacity"), XS(""), &capacity, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Dynasty"), XS(""), &dynasty, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Elf Town"), XS(""), &elfTown, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Galactic"), XS(""), &galactic, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Meadow"), XS(""), &meadow, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Ruby"), XS(""), &ruby, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Sanctuary"), XS(""), &sanctuary, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Stranded"), XS(""), &stranded, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Spooktopia"), XS(""), &spooktopia, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Utopia"), XS(""), &utopia, false, [this] { return (game.selected == 0 || game.selected == 1) && teamsize.selected == 1; });
    addBool(XS("Alpine"), XS(""), &alpine, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Amsterdam"), XS(""), &amsterdam, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Armada"), XS(""), &armada, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Bazaar"), XS(""), &bazaar, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Harvest"), XS(""), &harvest, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Beyond"), XS(""), &beyond, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Campsite"), XS(""), &campsite, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Snow Castle"), XS(""), &snowCastle, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Castle"), XS(""), &castle, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Festive Forest"), XS(""), &festiveForest, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Flourish"), XS(""), &flourish, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Flower Pots"), XS(""), &flowerPots, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Spellbrook"), XS(""), &spellbrook, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Snowfall City"), XS(""), &snowfallCity, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Sunset City"), XS(""), &sunsetCity, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Temple"), XS(""), &temple, false, [this] { return game.selected == 0 && teamsize.selected == 2; });
    addBool(XS("Gardens"), XS(""), &gardens, false, [this] { return game.selected == 0 && teamsize.selected == 3; });
    addBool(XS("Monument"), XS(""), &monument, false, [this] { return game.selected == 0 && teamsize.selected == 3; });
    addBool(XS("Rocky Heights"), XS(""), &rockyHeights, false, [this] { return game.selected == 0 && teamsize.selected == 3; });
    addBool(XS("Shrine"), XS(""), &shrine, false, [this] { return game.selected == 0 && teamsize.selected == 3; });
    addBool(XS("Sky Kingdom"), XS(""), &skyKingdom, false, [this] { return game.selected == 0 && teamsize.selected == 3; });
    addBool(XS("Timber"), XS(""), &timber, false, [this] { return game.selected == 0 && teamsize.selected == 3; });
    addBool(XS("Jungle"), XS(""), &jungle, false, [this] { return game.selected == 0 && teamsize.selected == 4; });
    addBool(XS("Wintergrove"), XS(""), &wintergrove, false, [this] { return game.selected == 0 && teamsize.selected == 4; });
    addBool(XS("Aero"), XS(""), &aero, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Beehive"), XS(""), &beehive, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Brutaxis"), XS(""), &brutaxis, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Castle "), XS(""), &castle2, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Facility"), XS(""), &facility, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Festive"), XS(""), &festive, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Haunted"), XS(""), &haunted, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Igloo"), XS(""), &igloo, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Library"), XS(""), &library, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Lighthouse"), XS(""), &lighthouse, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Mushroom"), XS(""), &mushroom, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Trick or Treat"), XS(""), &trickOrTreat, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Neighborhood"), XS(""), &neighborhood, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Oceanic"), XS(""), &oceanic, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Sandstorm"), XS(""), &sandstorm, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Sprout"), XS(""), &sprout, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Sway Bells"), XS(""), &swayBells, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Sway"), XS(""), &sway, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Tree Stump"), XS(""), &treeStump, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Turris"), XS(""), &turris, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Warped"), XS(""), &warped, false, [this] { return game.selected == 2 && teamsize.selected == 0; });
    addBool(XS("Ablaze"), XS(""), &ablaze, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Amulet"), XS(""), &amulet, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Atlantis"), XS(""), &atlantis, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Belfry"), XS(""), &belfry, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Cityscape"), XS(""), &cityscape, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Eggs"), XS(""), &eggs, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Enigma"), XS(""), &enigma, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Fairy Garden"), XS(""), &fairyGarden, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Fairytale Forest"), XS(""), &fairytaleForest, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Farmhouse"), XS(""), &farmhouse, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Gates"), XS(""), &gates, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Mithriller"), XS(""), &mithriller, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Mithril"), XS(""), &mithril, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("North Pole"), XS(""), &northPole, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Oasis"), XS(""), &oasis, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Orangewood"), XS(""), &orangewood, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Present Factory"), XS(""), &presentFactory, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Resurrected"), XS(""), &resurrected, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Stranded "), XS(""), &stranded2, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Vineyard"), XS(""), &vineyard, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Whirlwood"), XS(""), &whirlwood, false, [this] { return game.selected == 2 && teamsize.selected == 1; });
    addBool(XS("Spring"), XS(""), &spring, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Summer"), XS(""), &summer, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Winter"), XS(""), &winter, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Autumn"), XS(""), &autumn, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Cobalt"), XS(""), &cobalt, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Coven"), XS(""), &coven, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Cyberspace"), XS(""), &cyberspace, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Gingerbread"), XS(""), &gingerbread, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Grove "), XS(""), &grove2, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Hanging Gardens"), XS(""), &hangingGardens, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("O2"), XS(""), &o2, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Pirates"), XS(""), &pirates, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Prisma"), XS(""), &prisma, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Quantum"), XS(""), &quantum, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Rome"), XS(""), &rome, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Ruins"), XS(""), &ruins, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Serrano"), XS(""), &serrano, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Summer Coast"), XS(""), &summerCoast, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Temple "), XS(""), &temple2, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Monster Labs"), XS(""), &monsterLabs, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Tesla Labs"), XS(""), &teslaLabs, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("Tropical"), XS(""), &tropical, false, [this] { return game.selected == 2 && teamsize.selected == 2; });
    addBool(XS("SG4"), XS(""), &sg4, false, [this] { return game.selected == 3; });
    addBool(XS("Flurry"), XS(""), &flurry, false, [this] { return game.selected == 3; });
    addBool(XS("Blossom"), XS(""), &blossom, false, [this] { return game.selected == 3; });
    addBool(XS("Cursed Kingdom"), XS(""), &cursedKingdom, false, [this] { return game.selected == 3; });
    addBool(XS("Fallen Kingdom"), XS(""), &fallenKingdom, false, [this] { return game.selected == 3; });
    addBool(XS("Flashpoint"), XS(""), &flashpoint, false, [this] { return game.selected == 3; });
    addBool(XS("Mobius"), XS(""), &mobius, false, [this] { return game.selected == 3; });
    addBool(XS("Winterwood"), XS(""), &winterwood, false, [this] { return game.selected == 3; });
    addBool(XS("Northwood"), XS(""), &northwood, false, [this] { return game.selected == 3; });
    addBool(XS("Vista"), XS(""), &vista, false, [this] { return game.selected == 3; });
    addBool(XS("Backrooms"), XS(""), &backrooms, false, [this] { return game.selected == 4; });
    addBool(XS("Castle Town"), XS(""), &castleTown, false, [this] { return game.selected == 4; });
    addBool(XS("Chroma"), XS(""), &chroma, false, [this] { return game.selected == 4; });
    addBool(XS("Eso Hotel"), XS(""), &esoHotel, false, [this] { return game.selected == 4; });
    addBool(XS("Fairy Garden "), XS(""), &fairyGarden2, false, [this] { return game.selected == 4; });
    addBool(XS("Manor"), XS(""), &manor, false, [this] { return game.selected == 4; });
    addBool(XS("Museum"), XS(""), &museum, false, [this] { return game.selected == 4; });
    addBool(XS("Nectar Lake"), XS(""), &nectarLake, false, [this] { return game.selected == 4; });
    addBool(XS("Office Party"), XS(""), &officeParty, false, [this] { return game.selected == 4; });
    addBool(XS("Office"), XS(""), &office, false, [this] { return game.selected == 4; });
    addBool(XS("Pigment"), XS(""), &pigment, false, [this] { return game.selected == 4; });
    addBool(XS("Remnants"), XS(""), &remnants, false, [this] { return game.selected == 4; });
    addBool(XS("Spaceship"), XS(""), &spaceship, false, [this] { return game.selected == 4; });
    addBool(XS("Ghost House"), XS(""), &ghostHouse, false, [this] { return game.selected == 4; });
    addBool(XS("Toy House"), XS(""), &toyHouse, false, [this] { return game.selected == 4; });
    addBool(XS("Village "), XS(""), &village2, false, [this] { return game.selected == 4; });
    addBool(XS("Warehouse"), XS(""), &warehouse, false, [this] { return game.selected == 4; });
    addBool(XS("Witch School"), XS(""), &witchSchool, false, [this] { return game.selected == 4; });
    addBool(XS("Cave"), XS(""), &cave, false, [this] { return game.selected == 5; });
    addBool(XS("Flora"), XS(""), &flora, false, [this] { return game.selected == 5; });
    addBool(XS("Gardens "), XS(""), &gardens2, false, [this] { return game.selected == 5; });
    addBool(XS("Snow City"), XS(""), &snowCity, false, [this] { return game.selected == 5; });
    addBool(XS("Metropolis"), XS(""), &metropolis, false, [this] { return game.selected == 5; });
    addBool(XS("Primus"), XS(""), &primus, false, [this] { return game.selected == 5; });
    addBool(XS("Prison"), XS(""), &prison, false, [this] { return game.selected == 5; });
    addBool(XS("Relic"), XS(""), &relic, false, [this] { return game.selected == 5; });
    addBool(XS("School"), XS(""), &school, false, [this] { return game.selected == 5; });
    addBool(XS("Seaside"), XS(""), &seaside, false, [this] { return game.selected == 5; });
    addBool(XS("Steampunk"), XS(""), &steampunk, false, [this] { return game.selected == 5; });
    addBool(XS("Snowfall"), XS(""), &snowfall, false, [this] { return game.selected == 5; });
    addBool(XS("Subzero"), XS(""), &subzero, false, [this] { return game.selected == 5; });
    addBool(XS("Survival"), XS(""), &survival, false, [this] { return game.selected == 5; });
    addBool(XS("Synthwave"), XS(""), &synthwave, false, [this] { return game.selected == 5; });
    addBool(XS("Temple  "), XS(""), &temple3, false, [this] { return game.selected == 5; });
    addBool(XS("Terminal"), XS(""), &terminal, false, [this] { return game.selected == 5; });
    addBool(XS("Tokai"), XS(""), &tokai, false, [this] { return game.selected == 5; });
    addBool(XS("Presents"), XS(""), &presents, false, [this] { return game.selected == 5; });
    addBool(XS("Toys"), XS(""), &toys, false, [this] { return game.selected == 5; });
    addBool(XS("Venice"), XS(""), &venice, false, [this] { return game.selected == 5; });
    addBool(XS("Viaduct"), XS(""), &viaduct, false, [this] { return game.selected == 5; });
    addBool(XS("Village  "), XS(""), &village3, false, [this] { return game.selected == 5; });
    addBool(XS("Western"), XS(""), &western, false, [this] { return game.selected == 5; });
    addBool(XS("Zoo"), XS(""), &zoo, false, [this] { return game.selected == 5; });
    addBool(XS("Abyss"), XS(""), &abyss, false, [this] { return game.selected == 6; });
    addBool(XS("Evergreen"), XS(""), &evergreen, false, [this] { return game.selected == 6; });
    addBool(XS("Flowers"), XS(""), &flowers, false, [this] { return game.selected == 6; });
    addBool(XS("Forgotten Valley"), XS(""), &forgottenValley, false, [this] { return game.selected == 6; });
    addBool(XS("Room"), XS(""), &room, false, [this] { return game.selected == 6; });
    addBool(XS("Snowy Peaks"), XS(""), &snowyPeaks, false, [this] { return game.selected == 6; });
    addBool(XS("Underwater"), XS(""), &underwater, false, [this] { return game.selected == 6; });
    addBool(XS("Verdant"), XS(""), &verdant, false, [this] { return game.selected == 6; });
    addBool(XS("Altara"), XS(""), &altara, false, [this] { return game.selected == 7; });
    addBool(XS("Ashram"), XS(""), &ashram, false, [this] { return game.selected == 7; });
    addBool(XS("Campsite "), XS(""), &campsite2, false, [this] { return game.selected == 7; });
    addBool(XS("Empire"), XS(""), &empire, false, [this] { return game.selected == 7; });
    addBool(XS("Lago"), XS(""), &lago, false, [this] { return game.selected == 7; });
    addBool(XS("Lunala"), XS(""), &lunala, false, [this] { return game.selected == 7; });
    addBool(XS("Mall"), XS(""), &mall, false, [this] { return game.selected == 7; });
    addBool(XS("Oryx"), XS(""), &oryx, false, [this] { return game.selected == 7; });
    addBool(XS("Pirate's Paradise"), XS(""), &pirateSParadise, false, [this] { return game.selected == 7; });
    addBool(XS("Prismaris"), XS(""), &prismaris, false, [this] { return game.selected == 7; });
    addBool(XS("Prosperity"), XS(""), &prosperity, false, [this] { return game.selected == 7; });
    addBool(XS("Solarscape"), XS(""), &solarscape, false, [this] { return game.selected == 7; });
    addBool(XS("Unearth"), XS(""), &unearth, false, [this] { return game.selected == 7; });
    addBool(XS("Valley"), XS(""), &valley, false, [this] { return game.selected == 7; });
    addBool(XS("City: Classic"), XS(""), &cityClassic, false, [this] { return game.selected == 8; });
    addBool(XS("City: Overhead"), XS(""), &cityOverhead, false, [this] { return game.selected == 8; });
    addBool(XS("City: Tunnel"), XS(""), &cityTunnel, false, [this] { return game.selected == 8; });
    addBool(XS("Colosseum: Column"), XS(""), &colosseumColumn, false, [this] { return game.selected == 8; });
    addBool(XS("Colosseum: Pergola"), XS(""), &colosseumPergola, false, [this] { return game.selected == 8; });
    addBool(XS("Colosseum: Temple"), XS(""), &colosseumTemple, false, [this] { return game.selected == 8; });
    addBool(XS("Cubic: Arches"), XS(""), &cubicArches, false, [this] { return game.selected == 8; });
    addBool(XS("Cubic: Gap"), XS(""), &cubicGap, false, [this] { return game.selected == 8; });
    addBool(XS("Cubic: Platforms"), XS(""), &cubicPlatforms, false, [this] { return game.selected == 8; });
    addBool(XS("Techno: Diverge"), XS(""), &technoDiverge, false, [this] { return game.selected == 8; });
    addBool(XS("Techno: Tiered"), XS(""), &technoTiered, false, [this] { return game.selected == 8; });
    addBool(XS("Techno: Zoid"), XS(""), &technoZoid, false, [this] { return game.selected == 8; });
    addBool(XS("Azure"), XS(""), &azure, false, [this] { return game.selected == 9; });
    addBool(XS("Cave "), XS(""), &cave2, false, [this] { return game.selected == 9; });
    addBool(XS("Downtown"), XS(""), &downtown, false, [this] { return game.selected == 9; });
    addBool(XS("Gingerbread "), XS(""), &gingerbread2, false, [this] { return game.selected == 9; });
    addBool(XS("Icy Outpost"), XS(""), &icyOutpost, false, [this] { return game.selected == 9; });
    addBool(XS("The Inferna"), XS(""), &theInferna, false, [this] { return game.selected == 9; });
    addBool(XS("North Pole "), XS(""), &northPole2, false, [this] { return game.selected == 9; });
    addBool(XS("Palace"), XS(""), &palace, false, [this] { return game.selected == 9; });
    addBool(XS("Town"), XS(""), &town, false, [this] { return game.selected == 9; });
    addBool(XS("Western "), XS(""), &western2, false, [this] { return game.selected == 9; });
    addBool(XS("Workshop"), XS(""), &workshop, false, [this] { return game.selected == 9; });
    addBool(XS("Apartments"), XS(""), &apartments, false, [this] { return game.selected == 10; });
    addBool(XS("Beanstalk"), XS(""), &beanstalk, false, [this] { return game.selected == 10; });
    addBool(XS("Beehive "), XS(""), &beehive2, false, [this] { return game.selected == 10; });
    addBool(XS("Circuit Board"), XS(""), &circuitBoard, false, [this] { return game.selected == 10; });
    addBool(XS("Clockwork"), XS(""), &clockwork, false, [this] { return game.selected == 10; });
    addBool(XS("Concrete"), XS(""), &concrete, false, [this] { return game.selected == 10; });
    addBool(XS("Cyberpunk"), XS(""), &cyberpunk, false, [this] { return game.selected == 10; });
    addBool(XS("Daisies"), XS(""), &daisies, false, [this] { return game.selected == 10; });
    addBool(XS("Data"), XS(""), &data, false, [this] { return game.selected == 10; });
    addBool(XS("Depths"), XS(""), &depths, false, [this] { return game.selected == 10; });
    addBool(XS("Dimensions"), XS(""), &dimensions, false, [this] { return game.selected == 10; });
    addBool(XS("Dungeon"), XS(""), &dungeon, false, [this] { return game.selected == 10; });
    addBool(XS("Geometric"), XS(""), &geometric, false, [this] { return game.selected == 10; });
    addBool(XS("Glitched"), XS(""), &glitched, false, [this] { return game.selected == 10; });
    addBool(XS("Groovy"), XS(""), &groovy, false, [this] { return game.selected == 10; });
    addBool(XS("Jungle "), XS(""), &jungle2, false, [this] { return game.selected == 10; });
    addBool(XS("Labyrinth"), XS(""), &labyrinth, false, [this] { return game.selected == 10; });
    addBool(XS("Lava"), XS(""), &lava, false, [this] { return game.selected == 10; });
    addBool(XS("Lilypads"), XS(""), &lilypads, false, [this] { return game.selected == 10; });
    addBool(XS("New Orleans"), XS(""), &newOrleans, false, [this] { return game.selected == 10; });
    addBool(XS("Pixels"), XS(""), &pixels, false, [this] { return game.selected == 10; });
    addBool(XS("Post Office"), XS(""), &postOffice, false, [this] { return game.selected == 10; });
    addBool(XS("Road Trip"), XS(""), &roadTrip, false, [this] { return game.selected == 10; });
    addBool(XS("Shanty Town"), XS(""), &shantyTown, false, [this] { return game.selected == 10; });
    addBool(XS("Shapes"), XS(""), &shapes, false, [this] { return game.selected == 10; });
    addBool(XS("Shelves"), XS(""), &shelves, false, [this] { return game.selected == 10; });
    addBool(XS("Shrine "), XS(""), &shrine2, false, [this] { return game.selected == 10; });
    addBool(XS("Space"), XS(""), &space, false, [this] { return game.selected == 10; });
    addBool(XS("Stained Glass"), XS(""), &stainedGlass, false, [this] { return game.selected == 10; });
    addBool(XS("Stairs"), XS(""), &stairs, false, [this] { return game.selected == 10; });
    addBool(XS("Tomes"), XS(""), &tomes, false, [this] { return game.selected == 10; });
    addBool(XS("Toxic"), XS(""), &toxic, false, [this] { return game.selected == 10; });
    addBool(XS("Triangles"), XS(""), &triangles, false, [this] { return game.selected == 10; });
    addBool(XS("Twisted"), XS(""), &twisted, false, [this] { return game.selected == 10; });
    addBool(XS("Under The Sea"), XS(""), &underTheSea, false, [this] { return game.selected == 10; });
    addBool(XS("Boardwalk"), XS(""), &boardwalk, false, [this] { return game.selected == 11; });
    addBool(XS("Office "), XS(""), &office2, false, [this] { return game.selected == 11; });
    addBool(XS("Chime"), XS(""), &chime, false, [this] { return game.selected == 11; });
    addBool(XS("China Town"), XS(""), &chinaTown, false, [this] { return game.selected == 11; });
    addBool(XS("Construction"), XS(""), &construction, false, [this] { return game.selected == 11; });
    addBool(XS("Facility "), XS(""), &facility2, false, [this] { return game.selected == 11; });
    addBool(XS("Goldrush"), XS(""), &goldrush, false, [this] { return game.selected == 11; });
    addBool(XS("Hacienda"), XS(""), &hacienda, false, [this] { return game.selected == 11; });
    addBool(XS("Harborstead"), XS(""), &harborstead, false, [this] { return game.selected == 11; });
    addBool(XS("Harvest "), XS(""), &harvest2, false, [this] { return game.selected == 11; });
    addBool(XS("Hospital"), XS(""), &hospital, false, [this] { return game.selected == 11; });
    addBool(XS("Humbug Street"), XS(""), &humbugStreet, false, [this] { return game.selected == 11; });
    addBool(XS("Kingston"), XS(""), &kingston, false, [this] { return game.selected == 11; });
    addBool(XS("Madhouse"), XS(""), &madhouse, false, [this] { return game.selected == 11; });
    addBool(XS("Nexus City"), XS(""), &nexusCity, false, [this] { return game.selected == 11; });
    addBool(XS("Plasma"), XS(""), &plasma, false, [this] { return game.selected == 11; });
    addBool(XS("Pripyat"), XS(""), &pripyat, false, [this] { return game.selected == 11; });
    addBool(XS("Sunset Terrace"), XS(""), &sunsetTerrace, false, [this] { return game.selected == 11; });
    addBool(XS("Spookavera"), XS(""), &spookavera, false, [this] { return game.selected == 11; });
    addBool(XS("Talavera"), XS(""), &talavera, false, [this] { return game.selected == 11; });
    addBool(XS("Town Square"), XS(""), &townSquare, false, [this] { return game.selected == 11; });
    addBool(XS("Tropica"), XS(""), &tropica, false, [this] { return game.selected == 11; });
    addBool(XS("Tuscany"), XS(""), &tuscany, false, [this] { return game.selected == 11; });
    addBool(XS("Winter Fair"), XS(""), &winterFair, false, [this] { return game.selected == 11; });
    // availability depends on the game ("Solo" entries keep the default condition)
    teamsize.entries[1].isAvailable = [this] { return game.selected <= 3 || game.selected == 8; };
    teamsize.entries[2].isAvailable = [this] { return game.selected == 0 || game.selected == 2; };
    teamsize.entries[3].isAvailable = [this] { return game.selected == 0; };
    teamsize.entries[4].isAvailable = [this] { return game.selected == 0; };
}

// 0x341be0
std::string HiveMapAvoider::getName() {
    return XS("HiveMapAvoider");
}

// 0x341c20
std::string HiveMapAvoider::getTranslationKey() {
    return XS("mod.hive_map_avoider.name");
}

// 0x342560
void HiveMapAvoider::onTick() {
    if (!sdk::backend().onHive) {
        if (enabled) setState(false);
        return;
    }
    if (!requeue) warpPending = requeuePending = false;
    if (!HiveUtils::inLobby()) return;
    if (warpPending) {                                           // back in the hub: the party follows, then a new game
        sdk::log(XS("Sent party to hub!"));
        sdk::sendChatOrCommand(XS("/p warp"));
        warpPending = false;
        requeuePending = true;
        requeueTimer = requeueDelay;
    } else if (requeuePending) {
        if (requeueTimer > 0) { --requeueTimer; return; }
        if (auto* hive = dynamic_cast<HiveUtils*>(ModuleManager::instance->find("HiveUtils"))) hive->requeueGame(true);
        requeuePending = false;
    }
}

// 0x341db0
void HiveMapAvoider::onEnable() {
    if (!sdk::getLocalPlayer() || sdk::backend().onHive) return;
    if (enabled) disable();
    sdk::log(std::format("{}Hive only", XS("§c")));
}

// 0x346e30
void HiveMapAvoider::onReceivePacket(void* packet, bool* cancel) {
    if (sdk::getPacketId(packet) != 9 || !sdk::at<std::string>(packet, 0x38).empty()) return;
    if (const auto type = sdk::at<std::uint8_t>(packet, 0xA0); type != 6 && type != 0) return;
    const std::string& text = sdk::at<std::string>(packet, 0xA8);
    if (!text.starts_with(XS("§b§l» §r§e"))) return;             // map announcement
    for (const Setting* s : settings) {
        if (s->type != SettingType::Bool || !*static_cast<const bool*>(s->value) || s->shownWhen && !s->shownWhen()) continue;
        std::string map = s->name;                               // spaces tell apart maps with the same name
        while (!map.empty() && std::isspace(static_cast<unsigned char>(map.back()))) map.pop_back();
        if (text.find(map) == std::string::npos) continue;
        sdk::log(XS("Avoided map!"));
        sdk::sendChatOrCommand(XS("/hub"));
        warpPending = true;
        return;
    }
}
