import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

# Читаем данные из CSV файла, сгенерированного C++ программой
try:
    df = pd.read_csv('speed_results.csv')
    print("✅ Данные успешно загружены из speed_results.csv")
    print("\nСодержимое файла:")
    print(df.to_string())
except FileNotFoundError:
    print("❌ Файл speed_results.csv не найден!")
    print("Сначала запустите C++ программу для генерации данных")
    exit(1)

# Извлекаем данные
razmery = df['Размер'].values
podpisi = [f'{x//1000}k' if x >= 1000 else str(x) for x in razmery]
podpisi = ['1k' if x == 1000 else '5k' if x == 5000 else '10k' if x == 10000 
           else '50k' if x == 50000 else '100k' if x == 100000 
           else '500k' if x == 500000 else '1M' for x in razmery]

lcg = df['ModifiedLCG'].values
bbs = df['ModifiedBBS'].values
hybrid = df['ChaoticHybrid'].values
mt19937 = df['mt19937'].values

# Создаём красивый график
plt.figure(figsize=(14, 8))

# Стили и цвета
colors = {
    'LCG': '#2E86AB',      # синий
    'BBS': '#A23B72',      # фиолетовый
    'Hybrid': '#F18F01',   # оранжевый
    'mt19937': '#C73E1D'   # красный
}

# Логарифмическая шкала для наглядности
plt.loglog(razmery, lcg, 'o-', color=colors['LCG'], 
           label='Modified LCG', linewidth=2.5, markersize=9, markeredgecolor='black', markeredgewidth=0.5)
plt.loglog(razmery, bbs, 's-', color=colors['BBS'], 
           label='Modified BBS', linewidth=2.5, markersize=9, markeredgecolor='black', markeredgewidth=0.5)
plt.loglog(razmery, hybrid, '^-', color=colors['Hybrid'], 
           label='Chaotic Hybrid', linewidth=2.5, markersize=9, markeredgecolor='black', markeredgewidth=0.5)
plt.loglog(razmery, mt19937, 'd-', color=colors['mt19937'], 
           label='mt19937 (стандартный)', linewidth=2.5, markersize=9, markeredgecolor='black', markeredgewidth=0.5)

# Оформление
plt.xlabel('Размер выборки (количество чисел)', fontsize=14, fontweight='bold')
plt.ylabel('Время генерации (миллисекунды)', fontsize=14, fontweight='bold')
plt.title('Сравнение скорости генерации случайных чисел\n(логарифмическая шкала)', 
          fontsize=16, fontweight='bold', pad=20)

# Легенда
plt.legend(fontsize=12, loc='upper left', framealpha=0.9, edgecolor='black')

# Сетка
plt.grid(True, alpha=0.3, which='both', linestyle='--', linewidth=0.5)
plt.gca().set_axisbelow(True)

# Настройка подписей на осях
plt.xticks(razmery, podpisi, fontsize=11, rotation=45)
plt.yticks(fontsize=11)

# Добавляем подписи значений для последних точек
for i, (x, y, name, color) in enumerate(zip(razmery, lcg, ['LCG']*len(razmery), [colors['LCG']]*len(razmery))):
    if x == 1000000:
        plt.annotate(f'{y:.1f} мс', (x, y), xytext=(10, 5), 
                    textcoords='offset points', fontsize=10, fontweight='bold',
                    color=color, bbox=dict(boxstyle='round,pad=0.3', facecolor='white', alpha=0.7))

for i, (x, y) in enumerate(zip(razmery, hybrid)):
    if x == 1000000:
        plt.annotate(f'{y:.1f} мс', (x, y), xytext=(10, -15), 
                    textcoords='offset points', fontsize=10, fontweight='bold',
                    color=colors['Hybrid'], bbox=dict(boxstyle='round,pad=0.3', facecolor='white', alpha=0.7))

for i, (x, y) in enumerate(zip(razmery, mt19937)):
    if x == 1000000:
        plt.annotate(f'{y:.1f} мс', (x, y), xytext=(10, -5), 
                    textcoords='offset points', fontsize=10, fontweight='bold',
                    color=colors['mt19937'], bbox=dict(boxstyle='round,pad=0.3', facecolor='white', alpha=0.7))

for i, (x, y) in enumerate(zip(razmery, bbs)):
    if x == 1000000:
        plt.annotate(f'{y:.1f} мс', (x, y), xytext=(10, 25), 
                    textcoords='offset points', fontsize=10, fontweight='bold',
                    color=colors['BBS'], bbox=dict(boxstyle='round,pad=0.3', facecolor='white', alpha=0.7))

# Добавляем таблицу с результатами
plt.tight_layout()
plt.savefig('graphic.png', dpi=300, bbox_inches='tight', facecolor='white')
plt.show()

# Расчёт производительности (числа в секунду)
print("\n" + "="*60)
print("📈 ПРОИЗВОДИТЕЛЬНОСТЬ (млн чисел в секунду):")
print("="*60)
print(f"Modified LCG:     {1000000 / lcg[-1]:.2f} млн/сек")
print(f"Chaotic Hybrid:   {1000000 / hybrid[-1]:.2f} млн/сек")
print(f"mt19937:          {1000000 / mt19937[-1]:.2f} млн/сек")
print(f"Modified BBS:     {1000000 / bbs[-1]:.2f} млн/сек")

# Коэффициенты ускорения
print("\n" + "="*60)
print("⚡ ОТНОСИТЕЛЬНАЯ СКОРОСТЬ (относительно mt19937):")
print("="*60)
print(f"Modified LCG:     {mt19937[-1]/lcg[-1]:.2f}x быстрее")
print(f"Chaotic Hybrid:   {mt19937[-1]/hybrid[-1]:.2f}x быстрее")
print(f"Modified BBS:     {bbs[-1]/mt19937[-1]:.2f}x медленнее")