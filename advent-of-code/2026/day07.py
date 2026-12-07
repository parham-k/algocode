import collections
import enum
import sys

Coordinates = tuple[int, int]
Rule = tuple[str, "Instruction", tuple[str, str]]
OffsetMap = dict[tuple[str, str], tuple[str, int, int]]


class Instruction(enum.StrEnum):
    AT = "AT"
    FROM = "FROM"
    BETWEEN = "BETWEEN"
    EXTRAPOLATE = "EXTRAPOLATE"


class InstructionManager:
    def __init__(self) -> None:
        self._dependents: dict[str, list[Rule]] = collections.defaultdict(list)
        self._known: dict[str, Coordinates] = {}
        self._betweens: list[tuple[str, str, str]] = []
        self._parent: dict[str, tuple[str, Coordinates]] = {}

    def _find_root(self, key: str) -> tuple[str, Coordinates]:
        if key not in self._parent:
            self._parent[key] = (key, (0, 0))
            return key, (0, 0)
        p, (dx, dy) = self._parent[key]
        if p == key:
            return key, (0, 0)
        root, (rx, ry) = self._find_root(p)
        self._parent[key] = (root, (dx + rx, dy + ry))
        return self._parent[key]

    def _union(self, a: str, b: str, dx: int, dy: int) -> bool:
        ra, (ax, ay) = self._find_root(a)
        rb, (bx, by) = self._find_root(b)
        if ra == rb:
            return False
        self._parent[ra] = (rb, (bx + dx - ax, by + dy - ay))
        return True

    def _add_rule(self, target: str, instruction: Instruction, a: str, b: str) -> None:
        entry: Rule = (target, instruction, (a, b))
        self._dependents[a].append(entry)
        self._dependents[b].append(entry)

    def parse(self, line: str) -> None:
        tokens = line.split()
        if not tokens:
            return
        key = tokens[0]
        if tokens[2] == "at":
            x, y = map(int, tokens[-1].split(","))
            self._known[key] = (x, y)
        elif tokens[2] == "between":
            a, b = tokens[3], tokens[5]
            self._betweens.append((key, a, b))
            self._add_rule(key, Instruction.BETWEEN, a, b)
            self._add_rule(a, Instruction.EXTRAPOLATE, b, key)
            self._add_rule(b, Instruction.EXTRAPOLATE, a, key)
        elif tokens[-2] == "from":
            dx, dy = map(int, tokens[2].split(","))
            self._union(key, tokens[-1], dx, dy)
        else:
            raise ValueError(line)

    def _merge_between(self, mid: str, a: str, b: str, seen: OffsetMap) -> bool:
        ra, (ax, ay) = self._find_root(a)
        rb, (bx, by) = self._find_root(b)
        ox, oy = ax + bx, ay + by
        if ra == rb:
            return self._union(mid, ra, ox // 2, oy // 2)
        pair = (ra, rb) if ra <= rb else (rb, ra)
        if pair not in seen:
            seen[pair] = (mid, ox, oy)
            return False
        other_mid, oox, ooy = seen[pair]
        return self._union(mid, other_mid, (ox - oox) // 2, (oy - ooy) // 2)

    def _merge_extrapolate(
        self, dest: str, mid: str, other: str, seen: OffsetMap
    ) -> bool:
        rm, (mx, my) = self._find_root(mid)
        ro, (ox, oy) = self._find_root(other)
        dx, dy = 2 * mx - ox, 2 * my - oy
        if rm == ro:
            return self._union(dest, rm, dx, dy)
        pair = (rm, ro)
        if pair not in seen:
            seen[pair] = (dest, dx, dy)
            return False
        other_dest, odx, ody = seen[pair]
        return self._union(dest, other_dest, dx - odx, dy - ody)

    def _merge_components(self) -> dict[str, list[str]]:
        changed = True
        while changed:
            changed = False
            by_between: OffsetMap = {}
            by_extrap: OffsetMap = {}
            for mid, a, b in self._betweens:
                changed |= self._merge_between(mid, a, b, by_between)
                changed |= self._merge_extrapolate(a, mid, b, by_extrap)
                changed |= self._merge_extrapolate(b, mid, a, by_extrap)
        groups: dict[str, list[str]] = collections.defaultdict(list)
        for node in list(self._parent):
            root, _ = self._find_root(node)
            groups[root].append(node)
        return groups

    def _eval(
        self,
        instruction: Instruction,
        args: tuple[str, str],
    ) -> Coordinates | None:
        p = self._known.get(args[0])
        q = self._known.get(args[1])
        if p is None or q is None:
            return None
        if instruction == Instruction.BETWEEN:
            return (p[0] + q[0]) // 2, (p[1] + q[1]) // 2
        return 2 * q[0] - p[0], 2 * q[1] - p[1]

    def _propagate_group(
        self,
        key: str,
        groups: dict[str, list[str]],
        queue: collections.deque[str],
    ) -> None:
        if key not in self._parent:
            return
        kx, ky = self._known[key]
        root, (ox, oy) = self._find_root(key)
        rx, ry = kx - ox, ky - oy
        for peer in groups.pop(root, ()):
            if peer in self._known:
                continue
            _, (px, py) = self._find_root(peer)
            self._known[peer] = (rx + px, ry + py)
            queue.append(peer)

    def find(self, target: str) -> Coordinates:
        groups = self._merge_components()
        queue = collections.deque(self._known)
        while queue and target not in self._known:
            key = queue.popleft()
            self._propagate_group(key, groups, queue)
            for dest, instruction, args in self._dependents.get(key, ()):
                if dest in self._known:
                    continue
                res = self._eval(instruction, args)
                if res is not None:
                    self._known[dest] = res
                    queue.append(dest)
        if target not in self._known:
            raise RuntimeError(f"No path found to {target=}")
        return self._known[target]


def print_coordinates(target: str):
    im = InstructionManager()
    for line in sys.stdin:
        im.parse(line)
    x, y = im.find(target)
    print(f"{x},{y}")


if __name__ == "__main__":
    print_coordinates("X")  # SHOVEL for part1
