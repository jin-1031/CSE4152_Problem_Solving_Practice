import numpy as np

if __package__:
    from .fibo import fibo
else:
    from fibo import fibo


class GoldenRectangle:
    def __init__(self, n):
        self.fibonacci_list = self.fibo(n)

    @staticmethod
    def fibo(n):
        return fibo(n)[1]

    @staticmethod
    def right_operation(grid_cells, cur_rect_length, height, width):
        # height, width는 채울 정사각형의 왼쪽 위 좌표다.
        size = cur_rect_length
        grid_cells[height:height+size, width:width+size] = size
        return grid_cells

    down_operation = left_operation = up_operation = right_operation

    def get_golden_rectangle(self):
        f = self.fibonacci_list
        if not f:
            return np.zeros((0, 0))
        bottom = f[-1]
        right = bottom + (f[-2] if len(f) > 1 else 0)
        top, left = 0, 0
        grid = np.zeros((bottom, right))

        # 남은 영역의 왼쪽, 위, 오른쪽, 아래 순서로 정사각형을 떼어 낸다.
        for i, size in enumerate(reversed(f)):
            if i % 4 == 0:
                self.left_operation(grid, size, top, left)
                left += size
            elif i % 4 == 1:
                self.right_operation(grid, size, top, left)
                top += size
            elif i % 4 == 2:
                right -= size
                self.down_operation(grid, size, top, right)
            else:
                bottom -= size
                self.up_operation(grid, size, bottom, left)
        return grid


if __name__ == "__main__":
    print(GoldenRectangle(6).get_golden_rectangle())
