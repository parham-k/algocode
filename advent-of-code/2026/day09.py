import collections
import enum
import itertools
import sys
import typing

Grid = list[list[str]]
Position = tuple[int, int]

DIRECTIONS = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}
OPPOSITES = {"U": "D", "D": "U", "L": "R", "R": "L"}
VALIDS = {"#": "", "|": "UD", "-": "LR", "F": "DR", "7": "DL", "L": "UR", "J": "UL"}
TIMES = {"|": 2, "-": 3, "F": 5, "7": 7, "L": 11, "J": 13}


class Move(enum.IntFlag):
    UNKNOWN = 0
    INVALID = enum.auto()
    VALID = enum.auto()


class State:
    SHIFT: typing.ClassVar = {d: 2 * i for i, d in enumerate(DIRECTIONS.keys())}
    CHARS: typing.ClassVar = {v: k for k, v in VALIDS.items()}

    def __init__(self) -> None:
        self._state = 0

    def get(self, direction: str) -> Move:
        return Move((self._state >> State.SHIFT[direction]) & 3)

    def get_char(self) -> str:
        valids = "".join(d for d in DIRECTIONS if self.get(d) == Move.VALID)
        if len(valids) == 2:
            return State.CHARS[valids]
        remaining = "".join(d for d in DIRECTIONS if self.get(d) != Move.INVALID)
        return State.CHARS[remaining] if len(remaining) == 2 else "."

    def update(self, direction: str, move: Move) -> bool:
        if (cur := self.get(direction)) != Move.UNKNOWN:
            return cur == move
        self._state |= move << State.SHIFT[direction]
        d1, d2 = self._state & 0x55, self._state & 0xAA
        return d1.bit_count() <= 2 and d2.bit_count() <= 2

    def copy(self) -> "State":
        s = State()
        s._state = self._state
        return s


class DSU:
    def __init__(self, keys: typing.Iterable[Position], p=None, s=None) -> None:
        self._parent = {k: k for k in keys} if p is None else p
        self._size = {k: 1 for k in keys} if s is None else s

    def find(self, x: Position):
        while self._parent[x] != x:
            self._parent[x] = self._parent[self._parent[x]]
            x = self._parent[x]
        return x

    def union(self, a: Position, b: Position) -> bool:
        ra, rb = self.find(a), self.find(b)
        if ra == rb:
            return self._size[ra] == len(self._parent)
        if self._size[ra] < self._size[rb]:
            ra, rb = rb, ra
        self._parent[rb] = ra
        self._size[ra] += self._size[rb]
        return True

    def get_size(self, x: Position) -> int:
        return self._size[x]

    def copy(self) -> "DSU":
        return DSU((), self._parent.copy(), self._size.copy())


class Board:
    def __init__(self, grid: list[str], use_dsu: bool = False) -> None:
        indices = itertools.product(range(len(grid)), range(len(grid[0])))
        self._states = {(i, j): State() for i, j in indices if grid[i][j] != "#"}
        self._dsu = DSU(self._states) if use_dsu else None
        self._q: collections.deque[Position] = collections.deque()
        for i, j in self._states:
            c = grid[i][j]
            for d, (di, dj) in DIRECTIONS.items():
                if c != ".":
                    move = Move.VALID if d in VALIDS[c] else Move.INVALID
                    self._set_edge((i, j), d, move)
                elif (i + di, j + dj) not in self._states:
                    self._set_edge((i, j), d, Move.INVALID)

    def copy(self) -> "Board":
        b = Board.__new__(Board)
        b._states = {k: v.copy() for k, v in self._states.items()}
        b._dsu = self._dsu.copy() if self._dsu else None
        b._q = collections.deque()
        return b

    def _set_edge(self, pos: Position, d: str, move: Move) -> bool:
        if (current := self._states[pos].get(d)) != Move.UNKNOWN:
            return current == move
        if not self._states[pos].update(d, move):
            return False
        self._q.append(pos)
        neighbour = (pos[0] + DIRECTIONS[d][0], pos[1] + DIRECTIONS[d][1])
        if neighbour not in self._states:
            return move == Move.INVALID
        if not self._states[neighbour].update(OPPOSITES[d], move):
            return False
        if move == Move.VALID and self._dsu and not self._dsu.union(pos, neighbour):
            return False
        self._q.append(neighbour)
        return True

    def propagate(self) -> bool:
        while self._q:
            pos = self._q.popleft()
            if (c := self._states[pos].get_char()) == ".":
                continue
            for d in DIRECTIONS:
                move = Move.VALID if d in VALIDS[c] else Move.INVALID
                if not self._set_edge(pos, d, move):
                    return False
        return True

    def _prune_loops(self) -> tuple[bool, bool]:
        assert self._dsu is not None
        changed = False
        for (pos, state), d in itertools.product(self._states.items(), "DR"):
            neighbour = (pos[0] + DIRECTIONS[d][0], pos[1] + DIRECTIONS[d][1])
            if state.get(d) != Move.UNKNOWN or neighbour not in self._states:
                continue
            r0, r1 = self._dsu.find(pos), self._dsu.find(neighbour)
            if r0 != r1 or self._dsu.get_size(r0) == len(self._states):
                continue
            if not self._set_edge(pos, d, Move.INVALID):
                return False, False
            changed = True
        return True, changed

    def solve(self) -> "Board | None":
        changed = True
        while changed:
            if not self.propagate():
                return None
            ok, changed = self._prune_loops()
            if not ok:
                return None
        branch = None
        for (p, state), d in itertools.product(self._states.items(), DIRECTIONS):
            if state.get(d) == Move.UNKNOWN:
                branch = (p, d)
                break
        if branch is None:
            assert self._dsu is not None
            root = self._dsu.find(next(iter(self._states)))
            return self if self._dsu.get_size(root) == len(self._states) else None
        for move in (Move.VALID, Move.INVALID):
            new_board = self.copy()
            if new_board._set_edge(*branch, move) and (result := new_board.solve()):
                return result
        return None

    def get_print_time(self) -> int:
        total = 0
        for (i, j), st in self._states.items():
            total += TIMES.get(st.get_char(), 0) * (i + j * 1000 + 1)
        return total


def main() -> None:
    grid = sys.stdin.read().splitlines()

    b1 = Board(grid)
    b1.propagate()
    print(b1.get_print_time())

    b2 = Board(grid, use_dsu=True).solve()
    assert b2 is not None
    print(b2.get_print_time())


if __name__ == "__main__":
    main()
