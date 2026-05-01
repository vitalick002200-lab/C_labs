class Game:

	def __init__(self, title, scores, players):

		if len(title) <= 0:
			print("Назва не може бути пустою!")
		elif any(x < 0 for x in scores):
			print("Ціни не можуть бути від'ємними")
		elif players < 0:
			print("Гравці не можуть бути від'ємними")


		self.title = title
		self.scores = scores 
		self.players = players

	def total_score(self):
		return sum(self.scores) * self.players

	def __lt__(self, other):
		return self.total_score() < other.total_score()

	def __str__(self):
		return f"Назва гри - {self.title}, Загальний результат - {self.total_score()}"

game_list = []

games_amount = int(input("Введіть кількість ігор: "))

for games in range(games_amount):
    title = input(f"\nВведіть назву {games + 1} продукту: ")
    scores_input = input("Введіть ціни через пробіл: ")
    scores = [int(p) for p in scores_input.split()]       
    players = int(input("Введіть кількість гравців: "))
    game_list.append(Game(title, scores, players))

if games_amount >= 2:
	if game_list[0] < game_list[1]:
		print(f"{game_list[1].title} (1 гра) має більший загальний результат за {game_list[0].title}")
	else:
		print(f"{game_list[0].title} (0 гра) має більший загальний результат за {game_list[1].title}")


print("\nНевідсортовний список:")
for games in game_list:
	print(games)

game_list.sort()

print("\nВідсортований список ігор:")
for games in game_list:
	print(games)