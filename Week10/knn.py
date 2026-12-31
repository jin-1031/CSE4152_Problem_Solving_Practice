from collections import Counter

import numpy as np

my_n_neighbors = 32


class KNNModel:
    def __init__(self, n_neighbors):
        if n_neighbors < 1:
            raise ValueError("이웃 수는 양수여야 합니다.")
        self.n_neighbors = n_neighbors
        self.X_train = None
        self.y_train = None

    def load_data(self, file_name):
        import torch

        images, labels = torch.load(file_name, map_location="cpu", weights_only=True)
        return [img.reshape(-1).numpy() for img in images], labels

    def fit(self, X_train, y_train):
        if not len(X_train) or len(X_train) != len(y_train):
            raise ValueError("학습 데이터와 레이블 수를 확인하세요.")
        # uint8 상태에서 뺄셈이나 제곱을 하면 값이 범위를 벗어날 수 있다.
        self.X_train = np.asarray(X_train, dtype=np.float32)
        self.y_train = np.asarray(y_train).reshape(-1)

    def predict(self, X_test):
        if self.X_train is None:
            raise ValueError("먼저 fit을 실행하세요.")
        predictions = []
        k = min(self.n_neighbors, len(self.X_train))
        for x in np.asarray(X_test, dtype=np.float32):
            distances = np.sum((self.X_train - x)**2, axis=1)
            # 거리가 같으면 학습 데이터에 먼저 나온 순서로 선택한다.
            indices = np.argsort(distances, kind="stable")[:k]
            label_count = Counter(self.y_train[indices])
            predictions.append(label_count.most_common(1)[0][0])
        return predictions
