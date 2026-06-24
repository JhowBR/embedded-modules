INPUT ONLY (só leitura, sem output):
  GPIO 34, 35, 36 (VP), 39 (VN)

NÃO USAR (flash interna):
  GPIO 6, 7, 8, 9, 10, 11

BOOT SENSITIVOS (estado no boot importa):
  GPIO 0  — precisa estar LOW pra entrar em modo flash. Evita como output.
  GPIO 2  — precisa estar LOW no boot (LED embutido). Ok pra usar depois.
  GPIO 12 — HIGH no boot muda tensão da flash. Evita como output de pull-up.
  GPIO 15 — controla log de boot pelo Serial. Funciona, mas gera ruído no Monitor.

RESERVADOS POR PROTOCOLO (funcionam, mas cuidado):
  GPIO 1  (TX0) — Serial USB. Usar como GPIO desativa o Monitor.
  GPIO 3  (RX0) — Serial USB. Idem.
  GPIO 21 — I2C SDA padrão
  GPIO 22 — I2C SCL padrão

LIVRES SEM RESTRIÇÃO (use à vontade):
  GPIO 4, 5, 13, 14, 16, 17, 18, 19, 23, 25, 26, 27, 32, 33