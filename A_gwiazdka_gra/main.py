import pygame
import random
import heapq

# --- Ustawienia gry ---
GRID_SIZE = 20
CELL_SIZE = 30
WIDTH, HEIGHT = GRID_SIZE * CELL_SIZE, GRID_SIZE * CELL_SIZE
FPS = 10

# --- Kolory ---
WHITE = (255, 255, 255)
BLACK = (0, 0, 0)
GREEN = (0, 255, 0)
RED = (255, 0, 0)
BLUE = (0, 0, 255)

# --- A* ---
def heuristic(a, b):
    return abs(a[0] - b[0]) + abs(a[1] - b[1])

def astar(start, goal, grid):
    open_set = []
    heapq.heappush(open_set, (0, start))
    came_from = {}
    g_score = {start: 0}
    f_score = {start: heuristic(start, goal)}

    while open_set:
        _, current = heapq.heappop(open_set)

        if current == goal:
            path = []
            while current in came_from:
                path.append(current)
                current = came_from[current]
            path.reverse()
            return path

        x, y = current
        neighbors = [(x+1,y),(x-1,y),(x,y+1),(x,y-1)]
        for nx, ny in neighbors:
            if 0 <= nx < GRID_SIZE and 0 <= ny < GRID_SIZE:
                tentative_g = g_score[current] + 1
                neighbor = (nx, ny)
                if neighbor not in g_score or tentative_g < g_score[neighbor]:
                    came_from[neighbor] = current
                    g_score[neighbor] = tentative_g
                    f_score[neighbor] = tentative_g + heuristic(neighbor, goal)
                    heapq.heappush(open_set, (f_score[neighbor], neighbor))
    return []

# --- Inicjalizacja gry ---
pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
clock = pygame.time.Clock()
pygame.display.set_caption("Uciekaj przed przeciwnikiem!")

# --- Czcionka do wyświetlania punktów ---
font = pygame.font.SysFont(None, 36)

# --- Pozycje ---
player = (GRID_SIZE//2, GRID_SIZE//2)
enemy = (0, 0)
score = 0
food = (random.randint(0, GRID_SIZE-1), random.randint(0, GRID_SIZE-1))

# --- Kontroler ruchu przeciwnika ---
enemy_move_delay = 1.5  # ruch przeciwnika co 5 klatek
enemy_move_counter = 0

# --- Główna pętla gry ---
running = True
while running:
    clock.tick(FPS)
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # --- Ruch gracza ---
    keys = pygame.key.get_pressed()
    x, y = player
    if keys[pygame.K_LEFT] and x > 0:
        player = (x-1, y)
    if keys[pygame.K_RIGHT] and x < GRID_SIZE-1:
        player = (x+1, y)
    if keys[pygame.K_UP] and y > 0:
        player = (x, y-1)
    if keys[pygame.K_DOWN] and y < GRID_SIZE-1:
        player = (x, y+1)

    # --- Zbieranie punktów ---
    if player == food:
        score += 1
        food = (random.randint(0, GRID_SIZE-1), random.randint(0, GRID_SIZE-1))

    # --- Ruch przeciwnika co enemy_move_delay klatek ---
    enemy_move_counter += 1
    if enemy_move_counter >= enemy_move_delay:
        enemy_move_counter = 0
        path = astar(enemy, player, None)
        if path:
            enemy = path[0]

    # --- Sprawdzenie kolizji ---
    if player == enemy:
        print("Koniec gry! Twój wynik:", score)
        running = False

    # --- Rysowanie ---
    screen.fill(BLACK)
    pygame.draw.rect(screen, GREEN, (food[0]*CELL_SIZE, food[1]*CELL_SIZE, CELL_SIZE, CELL_SIZE))
    pygame.draw.rect(screen, BLUE, (player[0]*CELL_SIZE, player[1]*CELL_SIZE, CELL_SIZE, CELL_SIZE))
    pygame.draw.rect(screen, RED, (enemy[0]*CELL_SIZE, enemy[1]*CELL_SIZE, CELL_SIZE, CELL_SIZE))

    # --- Rysowanie licznika punktów ---
    score_text = font.render(f"Punkty: {score}", True, WHITE)
    screen.blit(score_text, (10, 10))

    pygame.display.flip()

pygame.quit()
