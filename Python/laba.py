class Product:
    def __init__(self, name, prices, quantity):
        # Валідація даних
        if quantity < 0:
            raise ValueError("Кількість не може бути від'ємною!")
        if not name:
            raise ValueError("Назва повинна існувати!")
        if any(x < 0 for x in prices):
            raise ValueError("Ціни мають бути додатніми!")

        self.name = name
        self.prices = prices  # Очікуємо список, наприклад [10, 12, 15]
        self.quantity = quantity
        
    def total_value(self):
        # Оскільки цін декілька, рахуємо від середньої або мінімальної. 
        # Візьмемо мінімальну для розрахунку вартості залишків:
        return sum(self.prices) * self.quantity

    def __lt__(self, other):
        return self.total_value() < other.total_value()

    def get_min_price(self):
        return min(self.prices)

    def __str__(self):
        return f"Продукт: {self.name} | Мін. ціна: {self.get_min_price()} | Кількість: {self.quantity}"

product_list = []

try:
    count = int(input("Введіть кількість видів продуктів: "))

    for _ in range(count):
        name = input("\nВведіть назву продукту: ")
        
        # Перетворюємо рядок "10 20 30" у список чисел [10, 20, 30]
        prices_input = input("Введіть ціни через пробіл: ")
        prices = [int(p) for p in prices_input.split()]
        
        quantity = int(input("Введіть кількість: "))

        # Створюємо об'єкт і додаємо в список
        item = Product(name, prices, quantity)
        product_list.append(item)

    # Вивід результатів
    print("\n--- Список продуктів ---")
    for prod in sorted(product_list): # Сортування за total_value завдяки __lt__
        print(prod)

except ValueError as e:
    print(f"Помилка: {e}")