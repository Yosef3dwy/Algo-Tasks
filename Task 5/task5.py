def printMatrix(matrix: list[list[bool]]) -> None:
  """
  Prints a matrix of booleans in a readable format.
  Arguments: matrix -- a 2D list of booleans
  """
  for row in matrix:
    print(" ".join(["1" if cell else "0" for cell in row]))

def seatKnights(n: int, friends: list[list[bool]]) -> list[int]:
  """
  King Arthur wishes to seat n > 2 knights around a circular table without any two enemies sitting next to one 
  another. Friendship and enmity are mutual, and each knight is friends with at least half of all n knights. Design 
  an algorithm that produces a valid circular seating. 
  Arguments: n -- the number of knights
             friends -- a 2D list of booleans where friends[i][j] is True if knight i and knight j are friends, 
                        and False otherwise. The list is symmetric.
  """

  # we will make knight 0 sit at the first position, and then we will try to seat the other knights in the remaining positions.

  totalKnightsMask = (1 << n) - 1
  dp = [[False for _ in range(n)] for _ in range(totalKnightsMask + 1)]
  dp[1][0] = True
  #printMatrix(dp)

  for d in range(1, totalKnightsMask + 1):
    #work only with subsets that include knight 0
    if not (d & 1):
      continue

    for j in range(1, n):
      if not (d & (1 << j)):
        continue

      prev = d ^ (1 << j)

      for k in range(n):
        if (prev & (1 << k)) and friends[k][j] and dp[prev][k]:
          dp[d][j] = True
          break

  # now we find the last knight that can sit next to knight 0
  last = -1
  for j in range(1, n):
    if dp[totalKnightsMask][j] and friends[j][0]:
      last = j
      break

  # if no such knight is found, return an empty list
  if last == -1:
    return []

  seating = []
  d = totalKnightsMask
  while d != 1:
    seating.append(last)
    d ^= (1 << last)

    for k in range(n):
      if (d & (1 << k)) and friends[k][last] and dp[d][k]:
        last = k
        break

  seating.append(0)
  seating.reverse()
  return seating

if __name__ == "__main__":
  # Test case 1
  friends = [
    [True, True, False, True],
    [True, True, True, False],
    [False, True, True, True],
    [True, False, True, True]
  ]
  n = len(friends)
  print("-" * 20)
  print()
  print("Test case 1: " + str(seatKnights(n, friends)))
  print()

  # Test case 2
  friends = [
    [True, True, False, True, True],
    [True, True, True, False, True],
    [False, True, True, True, True],
    [True, False, True, True, True],
    [True, True, True, True, True]
  ]
  print("-" * 20)
  print()
  print("Test case 2: " + str(seatKnights(len(friends), friends)))
  print()

  # Test case 3
  friends = [
    [True, False, False, True, True, True],
    [False, True, False, True, True, True],
    [False, False, True, True, True, True],
    [True, True, True, True, False, False],
    [True, True, True, False, True, False],
    [True, True, True, False, False, True]
  ]
  print("-" * 20)
  print()
  print("Test case 3: " + str(seatKnights(len(friends), friends)))
  print()
  print("-" * 20)