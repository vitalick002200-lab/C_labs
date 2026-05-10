import math
import matplotlib.pyplot as plt
from PIL import Image

class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def __str__(self):
        return f"({self.x}, {self.y})"

class CakeSolver:
    def __init__(self, side_length, candles):
        self.side = side_length
        self.candles = candles
        self.best_gap_angle = None

    def solve(self):
        if not self.candles:
            return True
        
        # 1. Перевірка на свічку в центрі
        for p in self.candles:
            if p.x == 0 and p.y == 0:
                print("Помилка: Свічка знаходиться в центрі (0,0).")
                return False

        # 2. Обчислення полярних кутів
        angles = sorted([math.atan2(p.y, p.x) for p in self.candles])
        n = len(angles)
        
        # 3. Пошук максимального кутового розриву
        max_gap = 0
        gap_start = 0
        
        for i in range(n):
            # Наступний кут (з урахуванням циклічності через 2*pi)
            next_angle = angles[(i + 1) % n]
            if i == n - 1:
                gap = (next_angle + 2 * math.pi) - angles[i]
            else:
                gap = next_angle - angles[i]
            
            if gap > max_gap:
                max_gap = gap
                gap_start = angles[i]

        # Пряма ділить площу порівну, якщо проходить через (0,0).
        # Одна частина пуста, якщо всі точки лежать в секторі менше пі.
        # Тобто розрив між точками має бути більше пі.
        if max_gap > math.pi:
            self.best_gap_angle = gap_start + max_gap / 2
            return True
        return False

    def visualize(self, result):
        fig, ax = plt.subplots(figsize=(6, 6))
        half = self.side / 2
        
        # Малюємо торт (квадрат)
        rect = plt.Rectangle((-half, -half), self.side, self.side, 
                             fill=False, color='brown', linewidth=2, label='Торт')
        ax.add_patch(rect)
        
        # Малюємо свічки
        xs = [p.x for p in self.candles]
        ys = [p.y for p in self.candles]
        ax.scatter(xs, ys, color='orange', zorder=3, label='Свічки')
        for i, p in enumerate(self.candles):
            ax.text(p.x, p.y, f" {i}", fontsize=9)

        # Малюємо розріз, якщо він можливий
        if result and self.best_gap_angle is not None:
            # Малюємо лінію через центр
            length = self.side * 0.7
            dx = math.cos(self.best_gap_angle) * length
            dy = math.sin(self.best_gap_angle) * length
            ax.plot([-dx, dx], [-dy, dy], 'r--', label='Розріз')

        ax.set_xlim(-half-1, half+1)
        ax.set_ylim(-half-1, half+1)
        ax.axhline(0, color='black', lw=0.5)
        ax.axvline(0, color='black', lw=0.5)
        ax.legend()
        ax.set_title("Розв'язок задачі")
        
        # Збереження через Matplotlib
        plt.savefig("result_plot.png")
        # Конвертація/відкриття через Pillow (вимога лаби)
        img = Image.open("result_plot.png")
        img.show()
        plt.show()

def main():
    try:
        side = float(input("Введіть довжину сторони торта: "))
        n = int(input("Введіть кількість свічок N: "))
        
        candles = []
        for i in range(n):
            line = input(f"Координати {i+1}-ї свічки (x y): ").split()
            x, y = map(int, line)
            
            # Валідація: чи в межах торта
            if abs(x) > side/2 or abs(y) > side/2:
                print(f"Свічка {i+1} поза тортом! Пропускаємо.")
                continue
            candles.append(Point(x, y))

        solver = CakeSolver(side, candles)
        can_cut = solver.solve()

        print(f"\nЧи можна розрізати: {'ТАК' if can_cut else 'НІ'}")
        solver.visualize(can_cut)

    except ValueError as e:
        print(f"Помилка вводу: {e}")

if __name__ == "__main__":
    main()