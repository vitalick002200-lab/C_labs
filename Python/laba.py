class Product:
	def __init__(self, name, prices, quantity):

		if quantity < 0:
			print("Значення не можуть бути від'ємними!")

		elif len(name) <= 0:
			print("Назва повинна існувати!") 		

		elif any(x < 0 for x in prices):
			print("Ціни мають бути додатніми!")

		self.name = name
		self.prices = prices
		self.quantity = quantity
		
	def total_value(self):
		return self.prices * self.quantity

	def __lt__(self, other):
		return self.total_value() < other.total_value()

	def get_min_price(self):
		return min(self.prices)

product_list = [Product("product1",[99999999999], 30), Product("product2", [500, 3], 200)]

if product_list[0] < product_list[1]:
	print(f"{product_list[0].name} є меншим за {product_list[1].name}")
else:
	print(f"перший продукт дорожчий")

product_list.sort()
for product in product_list:
	print(f"назва - {product.name}, ціни - {product.get_min_price()}, кількість - {product.quantity}")