"""OCS commands (the EC_ macros in src/enemy/ene_ctrl.h) and their argument counts."""

from typing import NamedTuple


class Command(NamedTuple):
    name: str
    argument_count: int


GOTO = "EC_GOTO"

COMMANDS = {
    0: Command("EC_WAIT", 1),
    1: Command("EC_MOVE_POINT", 4),
    3: Command("EC_STEER_POINT", 5),
    4: Command("EC_TURN_POINT", 4),
    5: Command("EC_JUMP", 6),
    6: Command("EC_LOOK_AROUND", 3),
    7: Command(GOTO, 1),
    8: Command("EC_ANIM", 2),
    9: Command("EC_ANIM_MOVE_POINT", 5),
    10: Command("EC_ANIM_TURN_POINT", 5),
    12: Command("EC_SET_POS", 3),
    13: Command("EC_END", 1),
    14: Command("EC_ELLIPSE", 5),
    15: Command("EC_ANIM_SET_ANGLE", 3),
    16: Command("EC_MOVE_POINT_LOCAL", 5),
    17: Command("EC_TURN_MOVE_POINT_LOCAL", 7),
    18: Command("EC_TURN_PLAYER", 1),
    19: Command("EC_RETURN", 1),
    20: Command("EC_ELLIPSE_FROM", 6),
    21: Command("EC_SET_MODEL", 1),
    22: Command("EC_TURN_MOVE_POINT_LOCAL_FLY", 5),
    23: Command("EC_STAY", 1),
    24: Command("EC_PLAYER_WALK", 4),
    25: Command("EC_PLAYER_WALK_ABS", 4),
    26: Command("EC_PLAYER_JUMP", 1),
    28: Command("EC_PLAYER_OCS", 2),
    29: Command("EC_SYNC", 1),
    30: Command("EC_SYNC_SET", 1),
    31: Command("EC_ANIM_STOP", 0),
    32: Command("EC_ANIM_START", 0),
    33: Command("EC_PLAYER_OCS_WAIT", 1),
    34: Command("EC_ANIM_WAIT", 3),
    35: Command("EC_TURN_MOVE_POINT", 7),
    36: Command("EC_SET_POS_ANGLE", 4),
    37: Command("EC_TALK", 1),
    38: Command("EC_ANIM_ONCE", 2),
    39: Command("EC_TURN", 4),
    40: Command("EC_STEER_POINT_ABS", 5),
    41: Command("EC_ANIM_MOVE_POINT_FLY", 5),
    42: Command("EC_PLAY_SOUND", 1),
    43: Command("EC_MOVE_POINT_FLY", 4),
}
