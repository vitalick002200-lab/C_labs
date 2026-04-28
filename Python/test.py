class UAString:
	ALLOWED_CHARS = "йцукенгшщзхїєждлорпавіфячсмитьбюґ ,.'"

	def __init__(self, text=""):
		self.text = ""
		self.length = 0
		if text:
			self.set_text(text)

	def is_ukrainian(self, text):
		if not text:
			return False
		lower_text = text.lower()
		for char in lower_text:
			if char not in self.ALLOWED_CHARS:
				return False
		return True

	def set_text(self, text):
		if self.is_ukrainian(text):
			self.text = text
			self.length = len(text)
		else:
			print(f"Текст: {text} містить неукраїнські символи")

	def input_string(self):
		while True:
			user_input = input("Введіть рядок: ")
			if self.is_ukrainian(user_input):
				self.set_text(user_input)
				break
			print("Некоректне Введення. Спробуйте знову")

	def __str__(self):
		return f"Рядок: {self.text} | Довжина {self.length}"

	def __lt__(self, other):
		return self.text.casefold() < other.text.casefold()

	def __mul__(self, other):
		sub = other.text if isinstance(other, UAString) else str(other)
		return sub.casefold() in self.text.casefold()

if __name__ == "__main__":
	print("Створення та введення даних")
	strings_array = [
		UAString("Київ"),
		UAString("Львів"),
		UAString("Абетка"),
		UAString("Test"),
		UAString()
	]

	strings_array[-1].input_string()

	print("Сортування за абеткою")
	strings_array.sort()
	for s in strings_array:
		if s.text:
			print(s)

	print("Перевірка входжень підрядків")
	found_any = False
	for i in range(len(strings_array)):
		if not strings_array[i].text:
			continue
		for j in range(len(strings_array)):
			if i != j:
				if strings_array[j] * strings_array[i]:
					print(f"Знайдено: {strings_array[i].text} входить у {strings_array[j].text}")
					found_any = True
	if not found_any:
		print("Не знайдено входження")
