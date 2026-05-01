class Products:
	def __init__(self, name, prices, quantity):
		if len(name) == 0:
			name = input("Ім'я має існувати\nПовторно введіть ім'я - ")
		elif any(x < 0 for x in prices):
			for x in prices:
				x = int(input("Ціна повина бути додатньою\nПовторно введіть ціни - "))
				prices = x
		elif quantity < 0:
			quantity = int(input("Кількість має бути додатньою\nПовторно введіть Кількість - "))

		self.name = name
		self.prices = prices
		self.quantity = quantity

	def total_value(self):
		return sum(self.prices) * self.quantity

	def __lt__(self, other):
		return self.total_value() < other.total_value()

	def __str__(self):
		return f"Назва {self.name}, Ціни - {self.prices}, Кількість - {self.quantity}"

	def min_price(self):
		return min(self.prices)

product_list = [Products("тест", [300, 5], 10), Products("тест2", [-1], 3)]

product_list.sort()

for product in product_list:
	print(product)