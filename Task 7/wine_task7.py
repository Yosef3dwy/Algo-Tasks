N_BARRELS = 1000
DAYS_LEFT = 35          # feast is in 5 weeks
DELAY = 30              # poison kills exactly 30 days after tasting
MAX_BASE = DAYS_LEFT - DELAY + 1   # taste on day 0..4 (deaths 30..34) or never -> 6 outcomes


def designWineTests(testers):
    # choose the smallest number of groups (base) that is enough
    base = 2
    while base ** testers < N_BARRELS:
        base += 1
    if base > MAX_BASE:
        return False, None, None

    # schedule[t][d] = barrels tester t tastes on day d
    schedule = [[[] for _ in range(base - 1)] for _ in range(testers)]

    # DIVIDE: split the range into "base" equal groups, one tester per level
    def split(lo, level):
        if level == testers:
            return
        size = base ** (testers - level - 1)
        for g in range(base):
            a = lo + g * size
            if a >= N_BARRELS:
                break
            if g > 0:   # group 0: tester does not taste, group g: tastes on day g-1
                schedule[level][g - 1].extend(range(a, min(a + size, N_BARRELS)))
            split(a, level + 1)

    split(0, 0)

    # CONQUER: each tester's result tells which group holds the poison
    def decoder(death_days):   # death day of each tester, None = survived
        lo = 0
        for level, day in enumerate(death_days):
            g = 0 if day is None else day - DELAY + 1
            lo += g * base ** (testers - level - 1)
        return lo

    return True, schedule, decoder

# simulates the deaths of testers given a schedule and a poisoned barrel
def simulate(schedule, poisoned):
    days = []
    for tester in schedule:
        died = None
        for d, barrels in enumerate(tester):
            if poisoned in barrels:
                died = d + DELAY
        days.append(died)
    return days


if __name__ == "__main__":
    # test for different numbers of testers
    for t in [10, 8, 4, 3]:
        ok, sch, dec = designWineTests(t)
        print(f"testers = {t}: possible = {ok}")
        if not ok:
            continue

        p = 50 # for each number of testers, test a few poisoned barrels (ex: 0, 537, 999)
        days = simulate(sch, p)
        print(f"  poisoned = {p:3d} -> deaths = {days} -> decoder says {dec(days)}\n")
