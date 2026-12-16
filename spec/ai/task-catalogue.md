# Task catalogue

## Purpose

What each task type does. The framework that runs tasks (slots, simple and complex tasks, abort
urgencies, per-frame order) is in [tasks.md](tasks.md); the full list of task type numbers is its
appendix. The catalogue is too long for one page, so it is split by family.

## Concepts

Every entry uses the framework's terms: a **simple** task is processed each frame and answers
"finished"; a **complex** task creates a first sub-task, creates the next one when a sub-task
finishes, and may switch sub-tasks in its *control* step. "Urgent", "leisurely" and "immediate" are
the abort urgencies 1, 0 and 2 of [tasks.md](tasks.md).

## Data

| Page | Task family | Type numbers |
|---|---|---|
| [tasks-movement.md](tasks-movement.md) | Standing, going to points and entities, following routes and nodes, wandering, fleeing, climbing, jumping, falling, getting up, swimming | 0, most of 200–277, 501–515, 900–939, 1303–1308 |
| [tasks-combat.md](tasks-combat.md) | Damage reactions, dying, fighting, guns, throwing, killing and attacking, ducking, cops and arrests | 100–110, 212–218, 230, 231, 250, 255, 263, 311, 415, 500, 600–604, 1000–1106 |
| [tasks-vehicle.md](tasks-vehicle.md) | Entering, leaving and driving vehicles, car door and seat animations, cars as weapons | 505–507, 700–834 |
| [tasks-ped-interaction.md](tasks-ped-interaction.md) | Say, facial, holding and passing objects, chat, partners, greeting, gangs, prostitutes, mobile phone | 106, 256, 257, 301–310, 425, 426, 1201–1219, 1309, 1600, 1604 |
| [tasks-misc.md](tasks-misc.md) | Group and script tasks, sequences, animations, attractors and use of objects, interiors, everything else | 233–278 (part), 401, 417, 1301, 1307, 1400–1408, 1800, 1801 |

The exact family of each type number is the "Page" column of the appendix of [tasks.md](tasks.md).

## Behaviour

Each family page has, per task type: the type number, simple or complex, its parameters, what it
does per frame (or its sub-task sequence), how it answers abort requests, and when it finishes.

## Interactions

- [tasks.md](tasks.md): the framework.
- [events.md](events.md): which events start which response tasks.
- [groups.md](groups.md): the group tasks and the tasks given to group members.

## Fidelity notes

See the family pages.

## Open questions

See the family pages.
