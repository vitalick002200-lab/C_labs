class Weather:
	def __init__(self, city, temperature):
		self.city = city
		self.temperature = temperature

	def get_info(self):
		return f"Місто - {self.city:8} | Температура - {self.temperature:5} "


class Rains(Weather):
	def __init__(self, city, temperature, rains):
		super().__init__(city, temperature)
		self.rains = rains

	def get_info(self):
		if self.rains:
			is_raining = " Дощить"
		else:
			is_raining = " Не дощить"
		return super().get_info() + f"| Чи дощить - {is_raining}"


class Snows(Weather):
	def __init__(self, city, temperature, snows):
		super().__init__(city, temperature)
		self.snows = snows

	def get_info(self):
		if self.snows:
			is_snowing = " Сніжить"  
		else:
	 		is_snowing = " Не падає сніг"
		return super().get_info() + f"| Чи падає сніг - {is_snowing}"


weather_in_citys = [
    Rains("Львів", 12, True),
    Rains("Одеса", 18, False),
    Rains("Городок", 40, True),
    Snows("Київ", -2, True),
    Snows("Харків", -5, False),
    Snows("Комарно", -30, True)
]

total_temperature = 0
for day in weather_in_citys:
	total_temperature += day.temperature


average_temperature = total_temperature / len(weather_in_citys)


bad_weather_days = 0
for day in weather_in_citys:
	if isinstance(day, Rains) and day.rains:
		bad_weather_days += 1
	elif isinstance(day, Snows) and day.snows:
		bad_weather_days += 1


sorted_days = []
for day in weather_in_citys:
	sorted_days.append([day.temperature, day.city])


sorted_days.sort()


for day in weather_in_citys:
	print(day.get_info())


print(f"Середня температура - {average_temperature}")
print(f"Кількість днів з опадами - {bad_weather_days}")


print("Відсортовані міста за температурою:")
for day in sorted_days:
	print(f"{day[1]:8} | {day[0]}")