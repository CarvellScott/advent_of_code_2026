#!/usr/bin/env python3
import collections
import fileinput

def main():
    with open("day_1_input.txt", "r") as f:
        nums = [int(_.strip()) for _ in f.readlines()]
        counter = collections.Counter(nums)
        counts = counter.most_common()
        most_common_three = list(zip(*counts[:3]))[0]
        least_common_three = list(zip(*counts[-3:]))[0]
        print(least_common_three, most_common_three)
        most_common_product = 1
        least_common_product = 1
        for _ in range(3):
            most_common_product *= most_common_three[_]
            least_common_product *= least_common_three[_]
        print(most_common_product, least_common_product)
    pass

if __name__ == "__main__":
    main()

