from typing import List, Tuple


def fibo(n: int) -> Tuple[int, List[int]]:
    if n < 0:
        raise ValueError("n은 0 이상이어야 합니다.")
    f1, f2 = 0, 1
    f_list = []
    for _ in range(n):
        f_list.append(f2)
        f1, f2 = f2, f1 + f2
    # 0번째 항은 목록에서 제외한다.
    return f1, f_list


if __name__ == "__main__":
    for i in range(10):
        print(fibo(i))
