#include <string.h>
#include <stdio.h>
#include "scenes.h"
#include "npc.h"

/* Sentinel values for "unused" fields: -1 for alteration_flag_index,
 * altering_object_index, index_of_value_to_alter, is_enemy, and found.
 * These are set explicitly on every entry below since a plain designated
 * initializer would otherwise default them to 0, which is a valid index,
 * not "unused". */

struct scene scenes[AMOUNT_OF_SCENES] = {

/* -------------------------------------------------------------------------
 * PID 2 - quit
 * ------------------------------------------------------------------------- */
{
    .id = "g02",
    .zone = 0,
    .name = "Quit",
    .illustration = "g02",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You decided to drive away.\n\nGame Over",
    .scene_text_alt = "",
    .actions = { "", "", "", "" },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = { "", "", "", "" },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 3 - 1.1Abandoned Station Platform
 * ------------------------------------------------------------------------- */
{
    .id = "g03",
    .zone = 1,
    .name = "Abandoned Station Platform",
    .illustration = "g03",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You stand on the abandoned station platform. The mission is simple: find the missing woman and bring her back. The ruined station descends into darkness ahead.",
    .scene_text_alt = "",
    .actions = {
        "Descend into the station",
        "Abandon mission",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g04",
        "g02",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 4 - 1.2 Station Concourse
 * ------------------------------------------------------------------------- */
{
    .id = "g04",
    .zone = 1,
    .name = "Station Concourse",
    .illustration = "g04_b",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .npc = 1,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "A gatekeeper watches the entrance. He is also an informant, and he will not talk without payment, persuasion, or a fight.",
    .scene_text_alt = "",
    .actions = {
        "Pay or bribe",
        "Negotiate",
        "Refuse and fight",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g05",
        "g10",
        "g06",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 5 - 1.4 Turnstile Market
 * ------------------------------------------------------------------------- */
{
    .id = "g05",
    .zone = 1,
    .name = "Turnstile Market",
    .illustration = "g05",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The old ticket concourse is now a crowded market of stalls, cable-fed bulbs and tarp awnings. A rented-room stairwell, an old service door and unmarked steps into the dark offer different ways forward.",
    .scene_text_alt = "",
    .actions = {
        "Descend to the Platform's Edge",
        "Try the service door",
        "Rent a room",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g11",
        "g35",
        "g44",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 6 - 1.1_b Battle the Gatekeeper
 * ------------------------------------------------------------------------- */
{
    .id = "g06",
    .zone = 1,
    .name = "Battle the Gatekeeper",
    .illustration = "g04_b",
    .sprite_type = "gun_back",
    .sprite_x = 160, .sprite_y = 80, .sprite_w = 34, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The gatekeeper refuses to let you pass. A fight breaks out in the station entrance.",
    .scene_text_alt = "",
    .actions = {
        "Win the fight",
        "Lose the fight",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g07",
        "g08",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = 0,
    .win_target_id = "g07",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 7 - 1.3 Track Rats' Den
 * ------------------------------------------------------------------------- */
{
    .id = "g07",
    .zone = 1,
    .name = "Track Rats' Den",
    .illustration = "g07",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "A derailed car has become a hideout for the Track Rats. They recognize the woman you are looking for. She passed through, carrying a strange metal token, and continued toward the market.",
    .scene_text_alt = "",
    .actions = {
        "Head to the Turnstile Market",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g05",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 8 - Battle lost
 * ------------------------------------------------------------------------- */
{
    .id = "g08",
    .zone = 0,
    .name = "Battle Lost",
    .illustration = "g08",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You died.\n\nGame Over",
    .scene_text_alt = "",
    .actions = { "", "", "", "" },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = { "", "", "", "" },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 9 - 0.0 car
 * ------------------------------------------------------------------------- */
{
    .id = "g09",
    .zone = 1,
    .name = "The Car",
    .illustration = "g09",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Your car is parked in front of the ruined metro entrance. This is the last moment you can turn back before entering the underground.",
    .scene_text_alt = "",
    .actions = {
        "Abandon mission",
        "Enter the ruined station",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g02",
        "g03",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 10 - 1.1_c Negotiate with the Gatekeeper
 * ------------------------------------------------------------------------- */
{
    .id = "g10",
    .zone = 1,
    .name = "Negotiate with Gatekeeper",
    .illustration = "g04_b",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .npc = 2,
    .skill_check = 3,
    .skill_check_type = 's',
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You try to convince the gatekeeper that you are worth letting through. He studies you carefully before deciding whether you belong in the station.\nHe will not let you in.",
    .scene_text_alt = "You try to convince the gatekeeper that you are worth letting through.\nYou may go.",
    .actions = {
        "Go back", // "Pass the negotiation"
        "", // "Fail the negotiation"
        "",
        ""
    },
    .actions_alt = { "Go", "", "", "" },
    .actions_target_ids = {
        "g06",
        "", // "g06"
        "",
        ""
    },
    .actions_target_ids_alt = { "g07", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 11 - 1.6 Platform's Edge
 * ------------------------------------------------------------------------- */
{
    .id = "g11",
    .zone = 1,
    .name = "Platform's Edge",
    .illustration = "g11",
    .sprite_type = "back",
    .sprite_x = 185, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The station lights end and raw concrete begins. Cold, wet air rises from somewhere below. Water moves in the darkness, and the safe part of the Sprawl is behind you.",
    .scene_text_alt = "",
    .actions = {
        "Accept the guide's help",
        "Descend alone",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g13",
        "g12",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* -------------------------------------------------------------------------
 * PID 12 - 2.1 Flood Control Chamber
 * ------------------------------------------------------------------------- */
{
    .id = "g12",
    .zone = 2,
    .name = "Flood Control Chamber",
    .illustration = "g12",
    .sprite_type = "back",
    .sprite_x = 40, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "A vast flood-control chamber surrounds you. A corroded catwalk crosses rising water while an old pump groans somewhere below. You must find a way across.",
    .scene_text_alt = "",
    .actions = {
        "Cross successfully",
        "Fall into the water",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g15",
        "g16",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 13 */
{
    .id = "g13",
    .zone = 2,
    .name = "Flood Chamber Guided",
    .illustration = "g12",
    .sprite_type = "",
    .sprite_x = 40, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Your guide reads the water like a language. They time your steps perfectly and lead you safely across the flooded chamber toward the Cistern Commons.",
    .scene_text_alt = "",
    .actions = {
        "Continue to the Cistern Commons",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g14",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 14 */
{
    .id = "g14",
    .zone = 2,
    .name = "Cistern Commons",
    .illustration = "g14",
    .sprite_type = "back",
    .sprite_x = 100, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The tunnels open into the Cistern Commons, a settlement of tents, salvaged shelters and lanterns scattered across still water. An older woman approaches and asks whether you came to drag the missing woman back or simply find her.",
    .scene_text_alt = "",
    .actions = {
        "Answer carefully",
        "Answer bluntly",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g18",
        "g19",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 15 */
{
    .id = "g15",
    .zone = 2,
    .name = "Flood Chamber Success",
    .illustration = "g12",
    .sprite_type = "back",
    .sprite_x = 40, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You keep your footing between the gaps in the catwalk and the pump's groaning cycles. The far ledge arrives sooner than expected. Voices can be heard somewhere ahead.",
    .scene_text_alt = "",
    .actions = {
        "Continue to the Cistern Commons",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g14",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 16 */
{
    .id = "g16",
    .zone = 2,
    .name = "Flood Chamber Failure",
    .illustration = "g17",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Your foot finds a gap. Cold water rises around you before you pull yourself out, soaked and bruised. The direct route is impossible; you must take the flooded access corridor.",
    .scene_text_alt = "",
    .actions = {
        "Take the long way around",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g17",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 17 */
{
    .id = "g17",
    .zone = 2,
    .name = "Flooded Access Corridor",
    .illustration = "g17",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You take the slower route through waist-deep water and debris. Eventually the corridor rises into a wider space lit by scavenged lanterns. Voices wait ahead.",
    .scene_text_alt = "",
    .actions = {
        "Continue to the Cistern Commons",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g14",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 18 */
{
    .id = "g18",
    .zone = 2,
    .name = "Commons - Patient",
    .illustration = "g14",
    .sprite_type = "back",
    .sprite_x = 100, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "\"I'm here to find her. What happens after that is not up to me.\" The woman accepts the answer. You are free to move through the Commons and speak with its people.",
    .scene_text_alt = "",
    .actions = {
        "Talk to the fisherman",
        "Talk to the mother",
        "Move toward the Clinic",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g21",
        "g22",
        "g20",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 19 */
{
    .id = "g19",
    .zone = 2,
    .name = "Commons - Blunt",
    .illustration = "g14",
    .sprite_type = "back",
    .sprite_x = 100, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "\"I don't have time to make friends down here. I need to find her.\" The woman's attitude closes off. Nobody in the Commons seems eager to help you now.",
    .scene_text_alt = "",
    .actions = {
        "Move toward the Clinic",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g20",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 20 */
{
    .id = "g20",
    .zone = 2,
    .name = "Clinic Access Check",
    .illustration = "g20",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The Clinic guard blocks the way. You need a good reputation, a Trackrat token, or enough nerve to get past him.",
    .scene_text_alt = "",
    .actions = {
        "Force enter the Clinic",
        "Try to bluff your way in",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g20b", // g27
        "g20c", // g27
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

{
    .id = "g20b",
    .zone = 2,
    .name = "Clinic Access Check",
    .illustration = "g20",
    .sprite_type = "back",
    .sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Do you want to attack The Clinic Guard?.",
    .scene_text_alt = "",
    .actions = {
        "Yes.",
        "No.",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g20b", // g27
        "g20", // g27
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy =  1,
    .win_target_id = "g27",
    .found = -1
},
{
.id = "g20c",
.zone = 2,
.name = "Clinic Access Check",
.illustration = "g20",
.sprite_type = "back",
.sprite_x = 140, .sprite_y = 80, .sprite_w = 41, .sprite_h = 130,
.skill_check = 3,
.skill_check_type = 0,
.alteration_flag_index = -1,
.altering_object_index = -1,
.scene_text = "You have tried to bluff your way in. Apperently it didn't work",
.scene_text_alt = "You have tried to bluff your way in and it worked.",
.actions = {
    "Force enter the Clinic",
    "",
    "",
    ""
},
.actions_alt = { "Go", "", "", "" },
.actions_target_ids = {
    "g20b",
    "",
    "",
    ""
},
.actions_target_ids_alt = { "g27", "", "", "" },
.index_of_value_to_alter = -1,
.new_value = 0,
.is_enemy = -1,
.win_target_id = "",
.found = -1
},

/* PID 21 - source passage content not recovered cleanly */
{
    .id = "g21",
    .zone = 2,
    .name = "Commons - Fisherman",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "PLACEHOLDER: Fisherman conversation from the original Twine passage.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "Move toward the Clinic",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g20",
        "g20",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 22 - source passage content not recovered cleanly */
{
    .id = "g22",
    .zone = 2,
    .name = "Commons - Mother",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "PLACEHOLDER: Mother mending nets conversation from the original Twine passage.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "Move toward the Clinic",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g20",
        "g20",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 23 */
{
    .id = "g23",
    .zone = 2,
    .name = "The Clinic",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The Clinic is a small alcove enclosed with tarp and salvaged plastic. A woman with augmented hands works among neatly arranged medical tools and refuses to waste time.",
    .scene_text_alt = "",
    .actions = {
        "Offer the Trackrat token",
        "Offer to help",
        "Explain why it matters",
        "Threaten her"
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g24",
        "g25",
        "g26",
        "g34"
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 24 */
{
    .id = "g24",
    .zone = 2,
    .name = "Clinic - Token",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You hold out the Trackrat token. The doctor recognizes its mark, accepts it as payment and agrees to tell you what she knows.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g32",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 25 */
{
    .id = "g25",
    .zone = 2,
    .name = "Clinic - Favor",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The doctor asks you to open a jammed access panel containing medical supplies. Get it open and the supplies can serve as payment.",
    .scene_text_alt = "",
    .actions = {
        "Open the access panel",
        "Try another approach",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g32",
        "g23",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 26 */
{
    .id = "g26",
    .zone = 2,
    .name = "Clinic - Talk",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You explain plainly why finding the woman matters to you. The doctor listens, weighing your words before deciding whether your reason is worth her time.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "Try another approach",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g32",
        "g23",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 27 */
{
    .id = "g27",
    .zone = 2,
    .name = "Clinic Entrance",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You enter through a service door into a dim hallway lit by a crooked neon lamp. Doors lead ahead, left and right, while the entrance behind offers a way back.",
    .scene_text_alt = "",
    .actions = {
        "Take the door ahead",
        "Take the door on the left",
        "Take the door on the right",
        "Turn back"
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g23",
        "g28",
        "g29",
        "g20"
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 28 */
{
    .id = "g28",
    .zone = 2,
    .name = "Clinic Laboratory",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The room looks like an old laboratory, abandoned except for whatever still lurks inside. You can explore it or return to the Clinic hallway.",
    .scene_text_alt = "",
    .actions = {
        "Explore",
        "Turn back",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g30",
        "g27",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 29 */
{
    .id = "g29",
    .zone = 2,
    .name = "Clinic Examination Room",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "An old medical examination room contains a large hospital bed. It is quiet enough that you could rest here.",
    .scene_text_alt = "",
    .actions = {
        "Rest",
        "Go back",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g31",
        "g27",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 30 */
{
    .id = "g30",
    .zone = 2,
    .name = "Clinic Laboratory Fight",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Something in the old laboratory attacks you. A fight breaks out among the abandoned equipment.",
    .scene_text_alt = "",
    .actions = {
        "Win the fight",
        "Lose the fight",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g27",
        "g08",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = 1,
    .win_target_id = "g27",
    .found = -1
},

/* PID 31 */
{
    .id = "g31",
    .save_point = 1,
    .zone = 2,
    .name = "Save Point 2",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You lock the door behind you. For a moment, you have a safe place to rest.",
    .scene_text_alt = "",
    .actions = {
        "Back to the Clinic",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g27",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 32 */
{
    .id = "g32",
    .zone = 2,
    .name = "Clinic Reveal",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The doctor tells you the woman came through twice. The second time she was tired and frightened, asking whether anyone ever really escaped. The doctor told her about an old line still running below the substations.",
    .scene_text_alt = "",
    .actions = {
        "Continue through the Shrine",
        "Move toward the Access Shaft",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g33",
        "g42",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 33 */
{
    .id = "g33",
    .zone = 2,
    .name = "The Shrine",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "A quiet chamber holds a wall of old ID cards, corp badges, photographs and handwritten names. An old man keeps watch over the memorial and reminds you that many people came underground to become someone else.",
    .scene_text_alt = "",
    .actions = {
        "Continue to the Access Shaft",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g42",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 34 */
{
    .id = "g34",
    .zone = 2,
    .name = "Clinic Threat",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You make it clear that you are armed and done asking nicely. The doctor gives you the information, but makes it equally clear that she does not want to see you again.",
    .scene_text_alt = "",
    .actions = {
        "Continue through the Shrine",
        "Move toward the Access Shaft",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g33",
        "g42",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 35 */
{
    .id = "g35",
    .zone = 1,
    .name = "Maintenance Office",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The old maintenance office is surprisingly intact. Transit maps cover the walls, including an unlabeled line that descends deeper than the others. A warped metal cabinet remains locked.",
    .scene_text_alt = "",
    .actions = {
        "Force the cabinet",
        "Read the logs",
        "Leave",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g36",
        "g37",
        "g05",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 36 */
{
    .id = "g36",
    .zone = 1,
    .name = "Maintenance Cabinet",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The cabinet contains a coil of cable, heavy waterproof gloves and a dead hand-crank lantern. Whoever stored them expected to return. They never did.",
    .scene_text_alt = "",
    .actions = {
        "Read the staff logs",
        "Leave",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g37",
        "g05",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 37 */
{
    .id = "g37",
    .zone = 1,
    .name = "Maintenance Logs",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The waterlogged logs describe lower lines being officially suspended while secretly remaining operational. The final entry says the deep line still moves, though nobody knows where or why.",
    .scene_text_alt = "",
    .actions = {
        "Leave",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g05",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 38 */
{
    .id = "g38",
    .zone = 2,
    .name = "Rival Retrieval Team",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Two figures in corp-issue gear block the corridor. They are looking for the same woman and make it clear that their client may have very different plans for her.",
    .scene_text_alt = "",
    .actions = {
        "Let them pass",
        "Push back",
        "Ask who they work for",
        "",
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g39",
        "g40",
        "g41",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 39 */
{
    .id = "g39",
    .zone = 2,
    .name = "Rival Team - Avoid",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You keep your tongue and let the rival team pass. They move on with complete confidence, clearly unconcerned about you.",
    .scene_text_alt = "",
    .actions = {
        "Continue to the Access Shaft",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g42",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 40 */
{
    .id = "g40",
    .zone = 2,
    .name = "Rival Team - Confront",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "\"She's not property. Not theirs, not yours, not mine.\" The rival leader responds coldly. The disagreement turns into a fight.",
    .scene_text_alt = "",
    .actions = {
        "Win the fight",
        "Lose the fight",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g42",
        "g08",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = 2,
    .win_target_id = "g42",
    .found = -1
},

/* PID 41 */
{
    .id = "g41",
    .zone = 2,
    .name = "Rival Team - Probe",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You ask who the rival team works for. They refuse to give you a useful answer, hinting only that their goals may differ from yours.",
    .scene_text_alt = "",
    .actions = {
        "Continue to the Access Shaft",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g42",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 42 */
{
    .id = "g42",
    .zone = 2,
    .name = "Old Access Shaft",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The Commons fall away behind you. Ahead is a rusted vertical service shaft with a corroded ladder. There is no light below, only darkness and the promise of deeper tunnels.",
    .scene_text_alt = "",
    .actions = {
        "Descend into the Technical Tunnels",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g43",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 43 */
{
    .id = "g43",
    .zone = 3,
    .name = "The Substation",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The ladder ends in a vast technical space filled with old transformers and cable trunks. A mechanical drone still patrols the darkness, sweeping a thin red line across the floor.",
    .scene_text_alt = "",
    .actions = {
        "Try to slip past",
        "Attack the drone",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g46",
        "g47",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 44 */
{
    .id = "g44",
    .zone = 1,
    .name = "Rented Room",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "A narrow stairwell leads to a cheap rented room. The cot, bare bulb and unreliable lock are hardly luxurious, but the room is private. For the first time since entering the station, nobody is watching.",
    .scene_text_alt = "",
    .actions = {
        "Rest",
        "Go back",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g45",
        "g05",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 45 */
{
    .id = "g45",
    .save_point = 1,
    .zone = 1,
    .name = "Save Point 1",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You lock the door and rest. For a little while, the noise of the market is distant and the room feels almost safe.",
    .scene_text_alt = "",
    .actions = {
        "Back to the Market",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g05",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 46 */
{
    .id = "g46",
    .zone = 3,
    .name = "Drone Stealth",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You study the drone's patrol rhythm and try to move through the gap in its sweeping red light.",
    .scene_text_alt = "",
    .actions = {
        "Slip past the drone",
        "Fight the drone",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g48",
        "g47",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 47 */
{
    .id = "g47",
    .zone = 3,
    .name = "Substation Drone",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The old security drone engages you. Its systems have survived decades without supervision, and it attacks according to rules nobody remains to change.",
    .scene_text_alt = "",
    .actions = {
        "Win the fight",
        "Lose the fight",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g48",
        "g08",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = 3,
    .win_target_id = "g48",
    .found = -1
},

/* PID 48 */
{
    .id = "g48",
    .zone = 3,
    .name = "Relay Corridor",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Ancient hardware lines the corridor. Most of it is dead, but some lights still blink. At the far end stands a massive gate with a digital pad and hydraulic hinges.",
    .scene_text_alt = "",
    .actions = {
        "Try to crack the gate",
        "Blow the hinges",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g49",
        "g50",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 49 */
{
    .id = "g49",
    .zone = 3,
    .name = "Hack Gate",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You examine the gate's ancient electronic lock and attempt to bypass it.",
    .scene_text_alt = "",
    .actions = {
        "Hacked",
        "Failed",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g51",
        "g52",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 50 */
{
    .id = "g50",
    .zone = 3,
    .name = "Blow Hinges",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You fire at the hydraulic hinges. The gunshot echoes through the tunnels and attracts unwanted attention.",
    .scene_text_alt = "",
    .actions = {
        "Win the encounter",
        "Lose the encounter",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g51",
        "g08",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = 4,
    .win_target_id = "g51",
    .found = -1
},

/* PID 51 */
{
    .id = "g51",
    .zone = 3,
    .name = "Server Room",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Beyond the heavy door lies a warm, dim server room. Massive racks hum beneath layers of dust while amber and green lights pulse like a mechanical heartbeat.",
    .scene_text_alt = "",
    .actions = {
        "Examine the main terminal",
        "Walk toward the back door",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g53",
        "g54",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 52 */
{
    .id = "g52",
    .zone = 3,
    .name = "Gate Hack Failed",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The electronic lock defeats your attempt. The hydraulic hinges remain the obvious alternative.",
    .scene_text_alt = "",
    .actions = {
        "Blow the hinges",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g50",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 53 */
{
    .id = "g53",
    .zone = 3,
    .name = "Mainframe Terminal",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The ancient terminal reveals a hidden route map and a departure record. One line remains active despite having no destination or manifest. The mysterious train is real and nearby.",
    .scene_text_alt = "",
    .actions = {
        "Continue through the server room",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g54",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 54 */
{
    .id = "g54",
    .zone = 3,
    .name = "Tunnel Attack",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "Something attacks you in the tunnel beyond the server room. The passage is narrow and dark, leaving little room to avoid the fight.",
    .scene_text_alt = "",
    .actions = {
        "Win the encounter",
        "Lose the encounter",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g55",
        "g08",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = 5,
    .win_target_id = "g55",
    .found = -1
},

/* PID 55 */
{
    .id = "g55",
    .zone = 3,
    .name = "Engineer's Den",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The tunnel opens into a cluttered home of salvaged monitors and hand-run cables. The Engineer looks up from a workbench. They already know you are looking for her.",
    .scene_text_alt = "",
    .actions = {
        "Tell the truth",
        "Say you are here to bring her home",
        "Force the Engineer to talk",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g56",
        "g57",
        "g58",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 56 */
{
    .id = "g56",
    .zone = 3,
    .name = "Engineer - Honest",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "\"I don't know what happens after I find her. I was hired to find her, but I haven't decided what comes next.\" The Engineer considers your uncertainty.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g59",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 57 */
{
    .id = "g57",
    .zone = 3,
    .name = "Engineer - Scripted",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "\"I'm here to bring her home. That's the job.\" The Engineer immediately sees through the answer and refuses to accept it.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g60",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 58 */
{
    .id = "g58",
    .zone = 3,
    .name = "Engineer - Demand",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You refuse to waste time on riddles and demand to know where the woman is. The confrontation turns violent.",
    .scene_text_alt = "",
    .actions = {
        "Win the fight",
        "Lose the fight",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g61",
        "g08",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = 6,
    .win_target_id = "g61",
    .found = -1
},

/* PID 59 */
{
    .id = "g59",
    .zone = 3,
    .name = "Engineer - Reveal",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The Engineer finally tells you the truth. She is close, waiting rather than hiding. They give you directions to the platform and the old waiting room beside it.",
    .scene_text_alt = "",
    .actions = {
        "Continue to the Last Train Platform",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g62",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 60 */
{
    .id = "g60",
    .zone = 3,
    .name = "Engineer - Refused",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The Engineer is finished with you. They will not stop you, but they will not help either. The tunnels go where they go, and you must figure them out yourself.",
    .scene_text_alt = "",
    .actions = {
        "Force the Engineer to talk",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g58",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 61 */
{
    .id = "g61",
    .zone = 3,
    .name = "She's Here",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The Engineer goes down, and the woman steps from the corridor. She is furious that you attacked the one person who helped her, but she is willing to hear what you came to ask.",
    .scene_text_alt = "",
    .actions = {
        "Ask why she is here",
        "Tell her you must bring her home",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g64",
        "g65",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 62 */
{
    .id = "g62",
    .zone = 3,
    .name = "Last Train Platform",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The tunnel opens into an enormous intact platform lit by working lights. A whole train waits on the rails, dark and patient, as though it arrived moments ago.",
    .scene_text_alt = "",
    .actions = {
        "Approach the waiting room",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g63",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 63 */
{
    .id = "g63",
    .zone = 3,
    .name = "The Waiting Room",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The waiting room has become her home. Three salvaged terminals surround a cot and battery lantern. She sits at the keyboard, unsurprised to see you. The hidden train is real, and she intends to leave on it.",
    .scene_text_alt = "",
    .actions = {
        "Ask why she is here",
        "Tell her you must bring her home",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g64",
        "g65",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 64 */
{
    .id = "g64",
    .zone = 3,
    .name = "Why the Train",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "She explains that home was never really home. Her family treated her as an asset and a public face. She discovered the truth and decided to finish the old train project and escape somewhere beyond the life chosen for her.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g66",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 65 */
{
    .id = "g65",
    .zone = 3,
    .name = "The Job",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You explain that her father hired you to bring her home. She rejects his version of events and explains that she was raised as a corporate asset rather than simply as his daughter.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g66",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 66 */
{
    .id = "g66",
    .zone = 3,
    .name = "The Final Choice",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The train waits nearby. She leaves the final decision to you: take her back to her father, leave her behind and return alone, or board the train and disappear with her.",
    .scene_text_alt = "",
    .actions = {
        "Bring her back to her father",
        "Leave her and go back alone",
        "Get on the train with her",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g67",
        "g68",
        "g69",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 67 */
{
    .id = "g67",
    .zone = 3,
    .name = "Return With Her",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "She understands your decision before you speak. She closes the laptop and accepts that you will take her back. The choice is painful, but neither of you pretends it went well.",
    .scene_text_alt = "",
    .actions = {
        "Return to the surface",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g71",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 68 */
{
    .id = "g68",
    .zone = 3,
    .name = "Leave Her Behind",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You leave the way you came, through the waiting room and past the platform. The tunnels feel colder now. You decide to tell her father that you found nothing.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g70",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 69 */
{
    .id = "g69",
    .zone = 3,
    .name = "Escape Introduction",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "She accepts your decision with a small smile and explains what must be done. The thirty-year-old train needs three things: the engine repaired, the control systems restored and the cargo cars cleared.",
    .scene_text_alt = "",
    .actions = {
        "Get to work",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g72",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 70 */
{
    .id = "g70",
    .zone = 3,
    .name = "Ending - Alone",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You climb back to the surface and tell her father that you found nothing. He does not believe you, but pays you anyway. Somewhere below, a train that officially does not exist leaves an impossible platform with the woman aboard.\n\nTHE END",
    .scene_text_alt = "",
    .actions = { "", "", "", "" },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = { "", "", "", "" },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 71 */
{
    .id = "g71",
    .zone = 3,
    .name = "Ending - Return",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You return to the surface with her. Her father is relieved and pays you well. She stands beside him wearing the composed expression she learned long ago.\n\nTHE END",
    .scene_text_alt = "",
    .actions = { "", "", "", "" },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = { "", "", "", "" },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 72 */
{
    .id = "g72",
    .zone = 3,
    .name = "Train Work Platform",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The platform now feels less like a myth and more like a job site. Three problems stand between you and the train: the engine, the control cabin and the sealed cargo cars.",
    .scene_text_alt = "",
    .actions = {
        "Go to the engine compartment",
        "Go to the control cabin",
        "Go to the cargo cars",
        "Find her when everything is ready"
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g74",
        "g75",
        "g76",
        "g73"
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 73 */
{
    .id = "g73",
    .zone = 3,
    .name = "Departure",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "She waits at the platform edge beside the now-running train. There is no manifest and no destination, but the engine hums steadily. She looks at you and asks whether you are coming.",
    .scene_text_alt = "",
    .actions = {
        "Step aboard",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g81",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 74 */
{
    .id = "g74",
    .zone = 3,
    .name = "Engine Compartment",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The enormous engine housing is coated in grease and rust. A frozen coupling has kept the machine dead for decades. Fixing it will require force, patience and luck.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g77",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 75 */
{
    .id = "g75",
    .zone = 3,
    .name = "Control Cabin",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The cramped control cabin is packed with switches, cracked displays and patched cables. She is already inside, ready to restore the systems with your help.",
    .scene_text_alt = "",
    .actions = {
        "Continue",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g79",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 76 */
{
    .id = "g76",
    .zone = 3,
    .name = "Cargo Cars",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The cargo cars have been sealed for three decades. Something has survived inside and made itself at home among the rusted freight racks.",
    .scene_text_alt = "",
    .actions = {
        "Clear the cargo cars",
        "Lose the encounter",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g72",
        "g08",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = 7,
    .win_target_id = "g72",
    .found = -1
},

/* PID 77 */
{
    .id = "g77",
    .zone = 3,
    .name = "Engine Repair Success",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "After brute force, leverage and luck, the frozen coupling finally gives. Something deep inside the engine catches and turns. The machine is no longer completely dead.",
    .scene_text_alt = "",
    .actions = {
        "Back to the platform",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g72",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 78 */
{
    .id = "g78",
    .zone = 3,
    .name = "Engine Repair Failure",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The coupling refuses to move. When your grip finally fails, you hit the housing hard and split your knuckles. The repair will require another attempt.",
    .scene_text_alt = "",
    .actions = {
        "Try again",
        "Step back for now",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g74",
        "g72",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 79 */
{
    .id = "g79",
    .zone = 3,
    .name = "Control Repair Success",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You and the woman work together to reroute the power. The console lights flicker and stabilize. She admits, reluctantly, that you are actually useful.",
    .scene_text_alt = "",
    .actions = {
        "Back to the platform",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g72",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 80 */
{
    .id = "g80",
    .zone = 3,
    .name = "Control Repair Failure",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "You reroute the wrong junction and half the console goes dark. She quickly repairs your mistake and finishes the work herself, visibly irritated but not unkind.",
    .scene_text_alt = "",
    .actions = {
        "Back to the platform",
        "",
        "",
        ""
    },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = {
        "g72",
        "",
        "",
        ""
    },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
},

/* PID 81 */
{
    .id = "g81",
    .zone = 3,
    .name = "Train Departure",
    .illustration = "",
    .sprite_type = "",
    .sprite_x = 0, .sprite_y = 0, .sprite_w = 0, .sprite_h = 0,
    .skill_check = 0,
    .skill_check_type = 0,
    .alteration_flag_index = -1,
    .altering_object_index = -1,
    .scene_text = "The train doors seal behind you. The platform, tunnel and last lights of the Sprawl disappear into darkness and speed. She sits across from you as the unknown line carries you somewhere neither of you can name.\n\nTHE END",
    .scene_text_alt = "",
    .actions = { "", "", "", "" },
    .actions_alt = { "", "", "", "" },
    .actions_target_ids = { "", "", "", "" },
    .actions_target_ids_alt = { "", "", "", "" },
    .index_of_value_to_alter = -1,
    .new_value = 0,
    .is_enemy = -1,
    .win_target_id = "",
    .found = -1
}

};

int count_actions(const struct scene *scene, int force_alt) {
    int i;
    int count = 0;
    if (scene == NULL) { return 0; }

    for (i = 0; i < MAX_ACTIONS; i++) {
        if (force_alt<=0) {
            if (scene->actions[i][0] == '\0') { break; }
            count++;
        }
        else {
            if (scene->actions_alt[i][0] == '\0') { break; }
            count++;
        }
    }

    return count;
}


int get_scene_index_by_id(const char *sid) {
    int i;
    for (i = 0; i < AMOUNT_OF_SCENES; i++) {
        if (strcmp(scenes[i].id, sid) == 0) {
            return i;
        }
    }
    return -1;
}

struct scene *scene_scratch(void) {
    struct scene *s = &scenes[AMOUNT_OF_SCENES - 1];
    memset(s, 0, sizeof(*s));
    strcpy(s->id, SCRATCH_SCENE_ID);
    s->alteration_flag_index = -1;
    s->altering_object_index = -1;
    s->index_of_value_to_alter = -1;
    s->is_enemy = -1;
    s->found = -1;
    return s;
}

void scene_full_text(const struct scene *sc, int force_alt, char *out, size_t n) {
    const char *base = (force_alt <= 0) ? sc->scene_text : sc->scene_text_alt;
    const struct npc *np = npc_get(sc->npc);

    if (np != NULL && np->line[0] != '\0') { snprintf(out, n, "%s\n\n%s: %s", base, np->name, np->line); }
    else { snprintf(out, n, "%s", base); }
}

char scene_needs_test(const char *sid){
    int sindex = get_scene_index_by_id(sid);
    if (sindex < 0) { return 'n'; }
    if (scenes[sindex].skill_check > 0) { return scenes[sindex].skill_check_type; }
    return 'n';
}

int scene_test_difficulty(const char *sid) {
    int sindex = get_scene_index_by_id(sid);
    if (sindex < 0) { return 0; }
    return scenes[sindex].skill_check;
}
