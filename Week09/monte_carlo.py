import random
from math import isqrt


def estimate_pi(max_points):
    if max_points <= 0:
        raise ValueError("표본 수는 양수여야 합니다.")

    # 정사각형을 작은 칸으로 나누고 칸마다 한 점씩 뽑는다.
    # 남는 표본은 정사각형 전체에서 뽑는다.
    side = isqrt(max_points)
    in_markers = 0
    for i in range(side):
        for j in range(side):
            x = (i + random.random()) / side
            y = (j + random.random()) / side
            if x*x + y*y <= 1:
                in_markers += 1

    for _ in range(max_points - side*side):
        x, y = random.random(), random.random()
        if x*x + y*y <= 1:
            in_markers += 1

    # 단위 정사각형에서 사분원이 차지하는 비율은 π/4이다.
    return 4 * in_markers / max_points


if __name__ == "__main__":
    print(estimate_pi(1000000))
