#include "HiveUtils.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <format>
#include <regex>
#include "../core/Json.h"

HiveUtils::HiveUtils() : HudModule(0, Category::Category3, XS("Different utilities for TheHive")) {
    addBool(XS("AutoGG"), XS("Automatically sends GG in chat when a match ended"), &autogg, false);
    addBool(XS("Hide info"), XS("Hides Hive's information texts"), &hideInfo, false);
    addBool(XS("Clickable invites"), XS("Click party, friend and custom server invites in the opened chat to accept them"), &clickableInvites, false, {}, true);
    addBool(XS("Party overlay"), XS("Shows the members of your party"), &partyOverlay, false, {}, true);
    addFloat(XS("Party overlay size"), XS(""), &partyOverlaySize, 0.800000011920929f, 0.5f, 2.0f, [this] { return partyOverlay; }, true);
    partyOverlayFont.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Party overlay font"), XS(""), &partyOverlayFont, 1, [this] { return partyOverlay; }, true);
    addBool(XS("Party overlay isometric heads"), XS("Displays the heads in an isometric view"), &partyOverlayIsometricHeads, false, [this] { return partyOverlay; }, true);
    addBool(XS("Party overlay background"), XS(""), &partyOverlayBackground, true, [this] { return partyOverlay; }, true);
    addColor(XS("Party overlay background color"), XS(""), &partyOverlayBackgroundColor, Color{0.0f, 0.0f, 0.0f, 0.501960813999176f}, [this] { return partyOverlay && partyOverlayBackground; }, true);
    addFloat(XS("Party overlay roundness"), XS(""), &partyOverlayRoundness, 0.0f, 0.0f, 10.0f, [this] { return partyOverlay && partyOverlayBackground; }, true);
    addBool(XS("Party overlay outline"), XS(""), &partyOverlayOutline, false, [this] { return partyOverlay && partyOverlayBackground; }, true);
    addColor(XS("Party overlay outline color"), XS(""), &partyOverlayOutlineColor, Color{0.0f, 0.0f, 0.0f, 0.800000011920929f}, [this] { return partyOverlay && partyOverlayBackground && partyOverlayOutline; }, true);
    addBool(XS("AutoRQ"), XS("Automatically requeues when a match ended"), &autorq, false);
    addBool(XS("AutoDodge"), XS("Requeues when a specific player is in the lobby"), &autododge, false);
    autoggMessage.add(XS("gg"), 0).add(XS("GG"), 1).add(XS("Bingo!"), 2).add(XS("Good game!"), 3).add(XS("Good match!"), 4);
    addEnum(XS("AutoGG message"), XS("The message sent when AutoGG is enabled"), &autoggMessage, 0, [this] { return autogg; });
    addBool(XS("Warn"), XS("Only displays a warning if a dodged player is in the lobby instead of requeueing"), &warn, false, [this] { return autododge; });
    addBool(XS("Support"), XS("Requeues/Warns when nobody in the dodge list is in the lobby"), &support, false, [this] { return autododge; });
    addBool(XS("Must contain all"), XS("Only dodges if the full dodged list is in the lobby"), &mustContainAll, false, [this] { return autododge; });
    dodgemode.add(XS("Delay"), 0).add(XS("ActionBar"), 1).add(XS("Both"), 2);
    addEnum(XS("DodgeMode"), XS(""), &dodgemode, 0, [this] { return autododge; });
    addInt(XS("DodgeDelay"), XS("The delay between searching for people to dodge"), &dodgedelay, 5, 1, 120, [this] { return autododge && dodgemode.selected != 1; });
    addBool(XS("Detect game"), XS("Detects the current game"), &detectGame, true, [this] { return autorq || autododge; });
    game.add(XS("SkyWars"), 0).add(XS("Sky-Kits"), 1).add(XS("BedWars"), 2).add(XS("SurvivalGames"), 3).add(XS("MurderMystery"), 4).add(XS("Deathrun"), 5).add(XS("Block-Drop"), 6).add(XS("CTF"), 7).add(XS("Bridge"), 8).add(XS("Party"), 9).add(XS("Ground"), 10).add(XS("Gravity"), 11).add(XS("Hide"), 12).add(XS("Sky-Classic"), 13);
    addEnum(XS("Game"), XS("The game to play"), &game, 0, [this] { return (!autorq && autododge && !detectGame) || (autorq && !detectGame); });
    teamsize.add(XS("Solo"), 0).add(XS("Duo"), 1).add(XS("Squad"), 2).add(XS("Mega"), 3);
    addEnum(XS("TeamSize"), XS("The size of the team"), &teamsize, 0, [this] { return (!autorq && autododge && !detectGame) || (autorq && !detectGame); });
    // availability depends on the game ("Solo" entries keep the default condition)
    teamsize.entries[1].isAvailable = [this] { return game.selected <= 3 || game.selected == 8; };
    teamsize.entries[2].isAvailable = [this] { return game.selected == 0 || game.selected == 2 || game.selected == 13; };
    teamsize.entries[3].isAvailable = [this] { return game.selected == 0; };
}

// 0x356e20
std::string HiveUtils::getName() {
    return XS("HiveUtils");
}

// 0x3578d0
std::string HiveUtils::getDisplayName() {
    return XS("HiveUtils");
}

// 0x357a30
std::string HiveUtils::getTranslationKey() {
    return XS("mod.hive_utils.name");
}

// 0x35a1d0
void HiveUtils::onTick() {
    if (sdk::backend().partyTick) sdk::backend().partyTick();
    if (!sdk::getLocalPlayer() || !sdk::backend().onHive) return;
    if (requeuePending) {
        if (detectGame && sdk::backend().hiveLastGame.empty()) requeuePending = queueSent = false;
        else if (--requeueTimer == 0) {
            requeuePending = false;
            queueSent = true;
            if (detectGame) {
                sendQueue(XS("/q ") + sdk::backend().hiveLastQueue);
                sdk::log(std::format("{}Queuing: {}", XS("§a"), sdk::backend().hiveLastGame));
            } else requeueGame(true);
        }
    }
    const int before = queueDelay++;
    if (!autododge) return;
    if (warn) {
        if (support && queued) return;
    } else {
        bool urgent = dodgemode.selected == 1;                   // from the countdown shown
        if (dodgemode.selected == 2) {
            if ((countdown >= 6 || countdown == -1) && queueDelay < dodgedelay) return;
            urgent = countdown >= 0 && countdown <= 5;
        } else if (dodgemode.selected == 0 && queueDelay < dodgedelay) return;
        if (urgent && !(closing && before >= 29)) return;
    }
    closing = false;
    queueDelay = 0;
    if (!inLobby()) searchPlayers(true);
}

// 0x357bc0
void HiveUtils::onEnable() {
    if (!sdk::backend().onHive) sdk::log(std::format("{}This module can only be used on TheHive!", XS("§c")));
    requeuePending = false;
    requeueTimer = retries = 0;
    queueSent = false;
}

// 0x357ec0
void HiveUtils::onDisable() {
    if (sdk::backend().setPartyOverlay) sdk::backend().setPartyOverlay(false);        // 0xaea00
}

// 0x35a9f0
void HiveUtils::onFrame() {
    if (sdk::backend().setPartyOverlay) sdk::backend().setPartyOverlay(partyOverlay);   // 0xaea30, 0xaecd0
    if (sdk::screenName() != XS("nether_loading_progress_screen")) return;
    queued = false;
    pendingMaps.clear();
}

// 0x35d4f0
void HiveUtils::loadConfig(const Json& json) {
    HudModule::loadConfig(json);
    dodgedMaps.clear();
    for (std::string& line : sdk::readLines(dodgedFile))
        if (!line.empty()) dodgedMaps.push_back(std::move(line));
}

// 0x35ad60
void HiveUtils::onReceivePacket(void* packet, bool* cancel) {
    const int id = sdk::getPacketId(packet);
    const bool hive = sdk::backend().onHive;
    if (id == 0x58) {                                            // title: countdown of the action bar
        if (sdk::at<int>(packet, 0x30) != 4 || !hive) return;
        const std::string& text = sdk::at<std::string>(packet, 0x38);
        closing = false;
        countdown = -1;
        if (dodgemode.selected == 0 || !autododge || text.size() < 3 || text[1] != '\xA7' || text[2] != 'a' || text.ends_with(XS("..."))) return;
        const std::string word = text.substr(text.rfind(' ') + 1);   // "§a" followed by the number
        if (word.size() < 7) return;
        const std::string digits = word.substr(6);
        if (digits.empty() || !std::all_of(digits.begin(), digits.end(), [](char c) { return c >= '0' && c <= '9'; })) return;
        countdown = std::stoi(digits);
        closing = countdown < 4;
    } else if (id == 0x64) {
        if (inviteStep != 0 && hive) *cancel = answerInvite(packet);
    } else if (id == 0x56) {
        if (mutedSounds >= 1 && sdk::at<std::string>(packet, 0x30) == XS("random.pop2")) { --mutedSounds; *cancel = true; }
    } else if (id == 0x3D) {
        if (!hive) return;
        queueSent = requeuePending = false;
        retries = mutedSounds = 0;
        if (sdk::backend().partyReset) sdk::backend().partyReset();
    } else if (id == 9) {
        const auto type = sdk::at<std::uint8_t>(packet, 0xA0);
        if (!sdk::at<std::string>(packet, 0x38).empty() || type != 6 && type != 0 || !hive) return;
        const std::string& text = sdk::at<std::string>(packet, 0xA8);
        if (sdk::backend().partyMessage && sdk::backend().partyMessage(text)) { *cancel = true; return; }
        if (hideInfo && text.starts_with(XS("§6[§e!§6]"))) { *cancel = true; return; }
        if (queueSent) {
            if (text.find(XS("too quickly")) != std::string::npos) {   // another try later, twice at most
                requeuePending = retries < 2;
                if (requeuePending) requeueTimer = 15;
                retries = requeuePending ? retries + 1 : 0;
                queueSent = false;
                *cancel = true;
                return;
            }
            if (text.find(XS("Unknown command")) != std::string::npos) { *cancel = true; return; }
        }
        if (text.find(XS("Game OVER!")) == std::string::npos) return;
        if (autogg) sdk::sendChatOrCommand(autoggMessage.current().name);
        if (autorq) requeueGame(true);
    }
}

// 0x67ae0
bool HiveUtils::vf35() {
    return true;
}

// 0x35ff10
void HiveUtils::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 60.0f;
}

// 0x35ff50
void HiveUtils::render() {
    if (partyOverlay && sdk::getLocalPlayer() && partyMembers.size() > 1 && sdk::backend().onHive) { drawParty(partyLeader, partyMembers); return; }
    partySize = {};
}

// 0x360aa0
void HiveUtils::renderInEditor(bool selected) {
    if (!partyOverlay) { partySize = {}; return; }
    if (partyMembers.size() < 2) {                          // preview: the player alone
        const std::string& me = sdk::backend().skinPlayerName;
        drawParty(me, {{me, '7'}});
    } else drawParty(partyLeader, partyMembers);
    if (selected) drawEditorOverlay();
}

// 0x3620d0
Vec2 HiveUtils::getSize() {
    if (!partyOverlay) return {};
    return {std::max(partyOverlaySize * 40.0f, partySize.x), std::max(partyOverlaySize * 20.0f, partySize.y)};
}

void HiveUtils::sendQueue(const std::string& command) {
    sdk::sendChatOrCommand(command);
    queueDelay = 0;
}

void HiveUtils::requeueGame(bool hasLastGame) {
    const auto& last = sdk::backend().hiveLastGame;         // displayed name, then queue code
    if (hasLastGame && detectGame) {
        queueSent = true;
        requeuePending = false;
        requeueTimer = retries = 0;
        sendQueue(XS("/q ") + sdk::backend().hiveLastQueue);
        sdk::log(std::format("{}Queuing: {}", XS("§a"), last));
        return;
    }
    if (!teamsize.current().isAvailable()) teamsize.selected = 0;
    static constexpr const char* codes[] = {"sky", "sky-kits", "bed", "sg", "murder", "dr", "drop", "ctf", "bridge", "party", "ground", "grav", "hide", "sky-classic"};
    std::string command = XS("/q ");
    if (game.selected >= 0 && game.selected < 14) command += codes[game.selected];
    const int g = game.selected;
    if (g <= 3 || g == 8 || g == 13) {                       // games with team sizes
        if (!teamsize.current().isAvailable()) {
            sdk::log(std::format("{}Invalid team size for game '{}'!", XS("§c"), game.current().name));
            return;
        }
        static constexpr const char* suffix[] = {"", "-duos", "-squads", "-mega"};
        command += suffix[teamsize.selected];
        sdk::log(std::format("{}Queuing: {}, team size: {}", XS("§a"), game.current().name, teamsize.current().name));
    } else sdk::log(std::format("{}Queuing: {}", XS("§a"), game.current().name));
    sendQueue(command);
}

std::string HiveUtils::rankedName(const Member& m) {
    const char* tag = nullptr;
    switch (m.rank) {
        case 'a': tag = "+"; break;
        case 'c': tag = "YT"; break;
        case 'd': tag = "VIP"; break;
        case 'e': tag = "Hive"; break;
        case 'i': tag = "U"; break;
        default: return std::format("§{}{}", m.rank, m.name);
    }
    return std::format("§{}{}§8 [§{}{}§8]", m.rank, m.name, m.rank, tag);
}

void HiveUtils::drawPartyBackground(Vec2 at) {
    const float t = partyOverlayOutline ? sdk::snapThickness(partyOverlaySize) : 0.0f, radius = partyOverlaySize * partyOverlayRoundness;
    const float w = sdk::snap(partySize.x), h = sdk::snap(partySize.y);
    if (radius > 0.0f) {
        sdk::draw::roundedOutline(at, {w, h}, 10.0f, partyOverlayBackgroundColor, partyOverlayOutlineColor, t, std::max(t, radius));
        return;
    }
    const float r = w + at.x, b = h + at.y;
    const Color& line = partyOverlayOutlineColor;
    sdk::draw::begin(sdk::draw::Triangles);
    if (partyOverlayOutline) {
        sdk::draw::rect({at.x, at.y, r, at.y + t}, line, line.a);
        sdk::draw::rect({at.x, b - t, r, b}, line, line.a);
        sdk::draw::rect({at.x, at.y + t, at.x + t, b - t}, line, line.a);
        sdk::draw::rect({r - t, at.y + t, r, b - t}, line, line.a);
    }
    sdk::draw::rect({at.x + t, at.y + t, r - t, b - t}, partyOverlayBackgroundColor, partyOverlayBackgroundColor.a);
    sdk::draw::end();
}

void HiveUtils::drawParty(const std::string& leader, const std::vector<Member>& members) {
    const int f = partyOverlayFont.selected == 1 ? 6 : 7;
    const float k = partyOverlaySize, size = k * 7.0f / sdk::getFontHeight(1.0f, f);
    const std::string title = leader + "'s Party";
    const float titleWidth = sdk::getTextWidth(title, size, f), pad = k * 6.0f, head = k * 9.5f;
    float widest = titleWidth;
    for (const Member& m : members) widest = std::max(widest, sdk::getTextWidth(rankedName(m), size, f) + (head + k * 4.0f));
    partySize = {k * 5.0f + pad + widest, float(members.size() + 1) * k * 12.0f + k * 5.0f};
    const Vec2 at = getPosition(x, y);
    if (partyOverlayBackground) drawPartyBackground(at);
    float line = k * 8.0f + at.y;
    sdk::draw::middleText({(widest - titleWidth) * 0.5f + at.x + pad, line}, title, {1.0f / 3.0f, 1, 1.0f / 3.0f, 1}, size, f, true);
    for (const Member& m : members) {
        line += k * 12.0f;
        // the DLL centers the head on the y returned by 0xc7960, snapped to the font grid
        sdk::draw::middleText({at.x + pad + head + k * 4.0f, line}, rankedName(m), {1, 1, 1, 1}, size, f, true);
        if (!sdk::backend().hasHead || !sdk::backend().hasHead(m.name)) continue;
        if (partyOverlayIsometricHeads) sdk::draw::isometricHead(m.name, {at.x + pad + head * 0.5f, line}, k * 10.5f);
        else sdk::draw::playerHead(m.name, {at.x + pad, line - head * 0.5f}, head);
    }
}

bool HiveUtils::inLobby() {
    const auto& items = sdk::backend().inventory;
    for (std::size_t i = 0; i < 9 && i < items.size(); ++i)
        if (items[i] && items[i]->name.find(XS("pet_egg")) != std::string::npos) return true;
    return false;
}

bool HiveUtils::searchPlayers(bool leave) {
    bool result = support;
    std::vector<std::string> found;
    for (const std::string& player : sdk::backend().onlinePlayers) {
        std::string low = player;
        for (char& c : low) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (std::none_of(dodgedMaps.begin(), dodgedMaps.end(), [&](const std::string& entry) { return entry.find(low) != std::string::npos; })) continue;
        if (std::find(pendingMaps.begin(), pendingMaps.end(), player) != pendingMaps.end()) continue;   // already reported
        if (warn && !support) { found.push_back(player); result = true; continue; }
        result = !support;
        break;
    }
    if (!result) return false;
    if (mustContainAll && (found.size() == dodgedMaps.size()) == support) return false;
    if (!warn) {
        if (leave) requeueGame(true);
    } else if (support) {
        queued = true;
        sdk::notify(XS("HiveUtils - Warning"), XS("Nobody you support is in the lobby!"), 3.0f);
    } else for (const std::string& player : found) {
        pendingMaps.push_back(player);
        sdk::notify(XS("HiveUtils - Warning"), std::format("{} is in the lobby!", player), 3.0f);
    }
    return true;
}

bool HiveUtils::answerInvite(void* packet) {
    const auto forget = [this] { inviteStep = 0; mutedSounds = 0; return false; };
    if (sdk::steadyNanos() - inviteTime > 5000000000) return forget();
    const auto form = Json::parse(sdk::at<std::string>(packet, 0x38));
    if (!form || !form->contains(XS("type")) || form->at(XS("type")).string() != XS("form") || !form->contains(XS("buttons"))) return forget();
    const Json& buttons = form->at(XS("buttons"));
    std::optional<int> button;
    if (inviteStep == 1) {
        if (buttons.isArray() && buttons.array().size() > 1) button = 1;
    } else if (buttons.isArray()) {
        for (std::size_t i = 0; i < buttons.array().size() && !button; ++i) {
            static const std::regex format(XS("§."));
            const Json& b = buttons.array()[i];
            const std::string text = std::regex_replace(b.contains(XS("text")) ? b.at(XS("text")).string() : std::string(), format, "");
            if (text.starts_with(inviter)) button = static_cast<int>(i);
        }
    }
    if (sdk::backend().answerForm) sdk::backend().answerForm(sdk::at<int>(packet, 0x30), button);
    if (button) inviteStep = inviteStep == 1 ? 2 : 0;
    else {
        sdk::log(std::format("{}Could not find the custom server invite from {}!", XS("§c"), inviter));
        inviteStep = 0;
    }
    return true;
}
