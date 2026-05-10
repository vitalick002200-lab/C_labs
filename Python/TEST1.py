class Purchase:
	def __init__(self, name):
		self.name = name


class Clothing(Purchase):
	def __init__(self, name, price, size):
		super().__init__(name)
		self.price = price
		self.size = size


class Shoes(Purchase):
	def __init__(self, name, price, num_size):
		super().__init__(name)
		self.price = price
		self.num_size = num_size


purchases = [
	Clothing("test", 20, "M"),
	Shoes("test", 15, 39),
	Clothing("test1", 50, "XLL"),
	Shoes("test1", 100, 40)
]

total = {}

for client in purchases:
	if client.name in total:
		total[client.name] += client.price
	else:
		total[client.name] = client.price

sorted_total = sorted(total.items(), reverse = True)

for name, total in sorted_total:
	print (f"Name - {name} | Total price - {total}")