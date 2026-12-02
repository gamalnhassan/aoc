import fileinput
import heapq
import math
from collections import Counter

nums = []
for line in fileinput.input():
    line = line.rstrip("\n")
    if not line:
        break
    nums.append(int(line))

c = Counter(nums)
most_common = c.most_common()

print(math.prod([k for k, v in most_common[:3]]))
print(math.prod([k for k, v in most_common[-3:]]))
