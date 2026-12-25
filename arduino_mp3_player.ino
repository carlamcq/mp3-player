#include <SPI.h>
#include <SdFat.h>
#include <SFEMP3Shield.h>
#include <U8x8lib.h>

#define TOTAL_MUSICAS 5     // quantas musicas tem nas listas abaixo
#define VOLUME 25         
#define BOTAO_PLAY    3
#define BOTAO_PROXIMA 4
#define ROLAGEM_MS 350      // velocidade do nome passando na tela

SdFat sd;
SFEMP3Shield MP3player;
U8X8_SSD1306_128X64_NONAME_HW_I2C tela(U8X8_PIN_NONE);

// As listas ficam na memoria flash (PROGMEM) para sobrar memoria RAM.
// O numero entre [] e o tamanho maximo de cada nome + 1.
const char arquivos[][24] PROGMEM = {   // nome do arquivo no cartao
  "wink wink.mp3",
  "stateside.mp3",
  "BEAT UP CHANEL$.mp3",
  "illegal.mp3",
  "brand new chanel$.mp3",
};
const char nomes[][32] PROGMEM = {      // nome que aparece na tela
  "CHARLI XCX - Wink Wink",
  "PINKPANTHERESS - Stateside",
  "SLAYYTER - BEAT UP CHANEL$",
  "PINKPANTHERESS - Illegal",
  "SLAYYTER - brand new chanel$",
};

// Coelho 48x48 (icone 593 da fonte u8g2_font_streamline_all_t, ampliado 2x)
const uint8_t coelho[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xC0,
  0x30, 0x30, 0x30, 0x30, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xC0, 0x30, 0x30,
  0x30, 0x30, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
  0xFC, 0xFC, 0xFC, 0xFC, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0xFC, 0xFC,
  0xFC, 0xFC, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,
  0x3F, 0x3F, 0x3F, 0x3F, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x3F, 0x3F,
  0x3F, 0x3F, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xC0, 0x3C, 0x3C, 0x03, 0x03, 0x00, 0x00,
  0x00, 0x00, 0x30, 0x30, 0x00, 0x00, 0xC0, 0xC0, 0xC3, 0xC3, 0xC0, 0xC0, 0x00, 0x00, 0x30, 0x30,
  0x00, 0x00, 0x00, 0x00, 0x03, 0x03, 0x3C, 0x3C, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x33, 0x33, 0x30, 0x30, 0x0C, 0x0C, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x03, 0x0C, 0x0C, 0x0C, 0x0C,
  0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
  0x30, 0x30, 0x0C, 0x0C, 0x0C, 0x0C, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

boolean podeMudarPlay = true;
boolean podeMudarProxima = true;
boolean tocando = false;
boolean faixaComecou = false;  // a musica atual ja comecou?
boolean erroAoTocar = false;   // para nao tentar tocar sem parar quando da erro
uint8_t faixa = 0;             // qual musica da lista (0 = primeira)
char musica[24];               // nome do arquivo atual
uint8_t posRolagem = 0;
unsigned long ultimaRolagem = 0;

void setup() {
  delay(1000);   // espera a energia estabilizar (importante na bateria)
  Serial.begin(9600);
  pinMode(BOTAO_PLAY, INPUT_PULLUP);
  pinMode(BOTAO_PROXIMA, INPUT_PULLUP);

  tela.begin();
  tela.setFont(u8x8_font_chroma48medium8_r);
  desenharCoelho();

  // deixa o chip de musica quieto enquanto o cartao liga
  pinMode(MP3_XCS, OUTPUT);
  digitalWrite(MP3_XCS, HIGH);
  pinMode(MP3_XDCS, OUTPUT);
  digitalWrite(MP3_XDCS, HIGH);

  // cartao SD: tenta na velocidade normal e, se falhar, mais devagar
  if (!sd.begin(SD_SEL, SPI_HALF_SPEED) && !sd.begin(SD_SEL, SPI_QUARTER_SPEED)) {
    mostrarErro("ERRO SD");
    sd.initErrorPrint();   // mostra o motivo no Monitor Serial
    while (1);             // sem cartao nao tem o que fazer
  }

  // chip de musica (codigo 6 = sem patches.053, pode ignorar)
  uint8_t resultado = MP3player.begin();
  if (resultado != 0 && resultado != 6) mostrarErro("ERRO CHIP");
  MP3player.setVolume(VOLUME, VOLUME);

  mostrarMusica();
  mostrarPlayPause();
}

void loop() {
  // botao PLAY/PAUSE
  int botaoPlay = digitalRead(BOTAO_PLAY);
  if (botaoPlay == 0) {
    if (podeMudarPlay == true) {
      tocando = !tocando;
      erroAoTocar = false;
      mostrarErro("");     // apaga erro antigo
      mostrarPlayPause();
    }
    podeMudarPlay = false;
  } else {
    podeMudarPlay = true;
  }

  // botao PROXIMA
  int botaoProxima = digitalRead(BOTAO_PROXIMA);
  if (botaoProxima == 0) {
    if (podeMudarProxima == true) {
      MP3player.stopTrack();
      proximaFaixa();
      erroAoTocar = false;
      mostrarErro("");
    }
    podeMudarProxima = false;
  } else {
    podeMudarProxima = true;
  }

  uint8_t estado = MP3player.getState();
  if (tocando == true) {
    // funcao play
    if (estado == paused_playback) {
      MP3player.resumeMusic();
    } else if (estado != playback && erroAoTocar == false) {
      if (faixaComecou == true) proximaFaixa();   // a musica acabou: vai para a proxima
      strcpy_P(musica, arquivos[faixa]);          // copia o nome da flash para a RAM
      if (MP3player.playMP3(musica) == 0) {
        faixaComecou = true;
      } else {
        erroAoTocar = true;       // nao conseguiu tocar: pausa e avisa
        tocando = false;
        mostrarPlayPause();
        mostrarErro("ERRO MP3");
        Serial.println(musica);
      }
    }
  } else {
    // funcao pause
    if (estado == playback) MP3player.pauseMusic();
  }

  // nome passando na tela
  if (millis() - ultimaRolagem > ROLAGEM_MS) {
    ultimaRolagem = millis();
    posRolagem++;
    desenharNome();
  }

  delay(30); // evita leituras repetidas dos botoes
}

void proximaFaixa() {
  faixa++;
  if (faixa >= TOTAL_MUSICAS) faixa = 0;
  faixaComecou = false;
  mostrarMusica();
}

// =================== Tela ===================
// A tela tem 16 colunas x 8 linhas de blocos de 8x8 pixels.
// Linhas 0-1: nome (amarelo) | Linhas 2-7: coelho, play/pause, contador e erro (azul)

void desenharCoelho() {
  uint8_t pedaco[48];
  for (uint8_t i = 0; i < 6; i++) {             // 6 faixas de 8 pixels = 48 de altura
    memcpy_P(pedaco, coelho + i * 48, 48);
    tela.drawTile(0, 2 + i, 6, pedaco);         // coluna 0, linha 2, 6 blocos de largura
  }
}

void desenharNome() {
  char nome[32];
  strcpy_P(nome, nomes[faixa]);
  uint8_t tam = strlen(nome);
  if (posRolagem >= tam + 3) posRolagem = 0;    // +3 espacos entre o fim e o comeco

  char linha[17];
  for (uint8_t i = 0; i < 16; i++) {
    uint8_t k = i;
    if (tam > 16) k = (posRolagem + i) % (tam + 3);   // nome comprido vai andando
    if (k < tam) linha[i] = nome[k];
    else         linha[i] = ' ';
  }
  linha[16] = '\0';
  tela.draw1x2String(0, 0, linha);              // letra alta, 16 letras por linha
}

void mostrarMusica() {
  posRolagem = 0;
  desenharNome();

  char contador[6];                             // ex.: "2/5"
  itoa(faixa + 1, contador, 10);
  strcat(contador, "/");
  itoa(TOTAL_MUSICAS, contador + strlen(contador), 10);
  tela.draw2x2String(10, 3, contador);
}

void mostrarPlayPause() {
  tela.setFont(u8x8_font_open_iconic_play_2x2); // icones de 16x16
  if (tocando == true) tela.drawGlyph(7, 3, 'E');   // E = play
  else                 tela.drawGlyph(7, 3, 'D');   // D = pause
  tela.setFont(u8x8_font_chroma48medium8_r);
}

void mostrarErro(const char* mensagem) {
  tela.drawString(7, 6, "         ");           // apaga (9 espacos)
  tela.drawString(7, 6, mensagem);
  if (mensagem[0] != '\0') Serial.println(mensagem);
}