// Execute the actual firmware setup/loop against simulated GPIO, Serial, OLED and ESP-NOW.
#include "../src/main.cpp"
#include <stdlib.h>

static unsigned checks = 0;
#define CHECK(expr) do { ++checks; if (!(expr)) { \
  fprintf(stderr,"FAIL APP line %d: %s\n",__LINE__,#expr); exit(1); } } while (0)
void fresh(bool radioFails = false, bool displayWorks = true) {
  Fake::reset(); Fake::radioFails=radioFails; Fake::displayWorks=displayWorks;
  Serial.clear(); game=zona::Game(); menuIndex=0;
  settings=Settings(); selectedMode=Mode::Dominacao;
  setup();
}
void step(uint32_t amount = 1) { Fake::now += amount; loop(); }
unsigned lit(uint8_t pin) {
  unsigned count=0;
  for (unsigned i=0;i<12;++i) if (Fake::pixels[pin][i]) ++count;
  return count;
}
void ready(uint8_t id,const uint8_t *mac) {
  zona::BaseMessage message={};
  strcpy(message.tipo,"READY"); message.baseId=id; message.seq=123;
  esp_now_recv_info_t info; memcpy(info.src_addr,mac,6);
  CHECK(Fake::callback()!=nullptr);
  Fake::callback()(&info,reinterpret_cast<const uint8_t *>(&message),sizeof(message));
}
void click(uint8_t pin) {
  Fake::pins[pin]=LOW; step(); step(31);
  Fake::pins[pin]=HIGH; step(); step(31);
}
int main() {
  // Local siren works even if Wi-Fi initialization fails.
  fresh(true);
  CHECK(screen==Screen::Menu && !bases.ready());
  CHECK(Fake::pins[hw::SIREN_GATE]==LOW);
  Serial.push('T'); loop();
  CHECK(screen==Screen::SirenTest && Fake::pins[hw::SIREN_GATE]==HIGH);
  uint32_t highAt=outputs.sirenStartedAt();
  Fake::now=highAt+4990; loop();
  CHECK(Fake::pins[hw::SIREN_GATE]==HIGH);
  Fake::now=highAt+5001; loop();
  CHECK(Fake::pins[hw::SIREN_GATE]==LOW);
  step(5005);
  CHECK(Fake::pins[hw::SIREN_GATE]==HIGH);
  Serial.push('X'); loop();
  CHECK(screen==Screen::Menu && Fake::pins[hw::SIREN_GATE]==LOW);
  step(12000);
  CHECK(Fake::pins[hw::SIREN_GATE]==LOW);

  fresh();
  CHECK(bases.ready());
  CHECK(Fake::pins[hw::SIREN_GATE]==LOW);
  // READY outside an armed round never starts a countdown or touches the siren.
  ready(1,hw::BASE1_MAC); ready(2,hw::BASE2_MAC); loop();
  CHECK(screen==Screen::Menu && Fake::pins[hw::SIREN_GATE]==LOW);
  CHECK(Fake::sent.empty());
  // An old 24-byte SIRENE packet cannot write the local GPIO.
  uint8_t oldSiren[24]={}; memcpy(oldSiren,"SIRENE",6); oldSiren[20]=255;
  esp_now_recv_info_t info; memcpy(info.src_addr,hw::BASE1_MAC,6);
  Fake::callback()(&info,oldSiren,24); loop();
  CHECK(Fake::pins[hw::SIREN_GATE]==LOW);
  // LED diagnostic never sounds the siren.
  Serial.push('L'); loop(); step(40);
  CHECK(screen==Screen::RingTest && lit(hw::BLUE_RING_DATA)==12 && lit(hw::RED_RING_DATA)==0);
  step(2000);
  CHECK(lit(hw::BLUE_RING_DATA)==0 && lit(hw::RED_RING_DATA)==12);
  CHECK(Fake::pins[hw::SIREN_GATE]==LOW);
  Serial.push('X'); loop(); step(40);
  CHECK(lit(hw::BLUE_RING_DATA)==0 && lit(hw::RED_RING_DATA)==0);

  // Real menu: Domination -> duration -> default local start -> zero delay.
  click(hw::BUTTON_SELECT);
  CHECK(screen==Screen::Configure && selectedMode==Mode::Dominacao);
  click(hw::BUTTON_SELECT);
  CHECK(field==Field::StartMode && !settings.remoteStart);
  click(hw::BUTTON_SELECT);
  CHECK(field==Field::Delay);
  settings.startDelaySeconds=0;
  click(hw::BUTTON_SELECT); step();
  CHECK(screen==Screen::Playing && game.running());
  CHECK(Fake::sent.empty()); // Local start and sound never send SIRENE over radio.
  step();
  Fake::pins[hw::BUTTON_NEXT]=LOW; step(); step(31); step(3001);
  CHECK(game.owner()==1 && Fake::pins[hw::SIREN_GATE]==HIGH);
  step(40);
  CHECK(lit(hw::BLUE_RING_DATA)==12 && lit(hw::RED_RING_DATA)==0);
  Fake::pins[hw::BUTTON_NEXT]=HIGH; step(); step(31);
  step(1500);
  CHECK(game.running() && game.blueMs()>=1400 && Fake::pins[hw::SIREN_GATE]==LOW);

  // Radio start: source MAC validation, both READYs, 10s, local sound and RESET burst.
  enterMenu(Fake::now); loop();
  settings=Settings::defaults(Mode::Bomba); settings.remoteStart=true;
  selectedMode=Mode::Bomba; startWaiting(Fake::now);
  uint8_t wrongMac[6]={1,2,3,4,5,6};
  ready(1,wrongMac); loop();
  CHECK(!bases.gate().blueReady());
  ready(1,hw::BASE1_MAC); loop();
  CHECK(bases.gate().blueReady() && !bases.gate().counting());
  ready(2,hw::BASE2_MAC); loop();
  CHECK(bases.gate().counting() && screen==Screen::Waiting);
  step(9900);
  CHECK(screen==Screen::Waiting);
  step(110);
  CHECK(screen==Screen::Playing && game.running() && Fake::pins[hw::SIREN_GATE]==HIGH);
  for (int i=0;i<8;++i) step(85);
  unsigned resets=0;
  for (const auto &tx:Fake::sent)
    if (tx.data.size()==sizeof(zona::BaseMessage) && memcmp(tx.data.data(),"RESET",5)==0) ++resets;
  CHECK(resets==16); // Eight pairs, both bases.
  CHECK(game.running());
  // OLED failure locks games but leaves the standalone Serial siren test available.
  enterMenu(Fake::now);
  fresh(false,false);
  CHECK(screen==Screen::Fatal && Fake::pins[hw::SIREN_GATE]==LOW);
  Serial.push('T'); loop();
  CHECK(screen==Screen::SirenTest && Fake::pins[hw::SIREN_GATE]==HIGH);
  Serial.push('X'); loop();
  CHECK(screen==Screen::Fatal && Fake::pins[hw::SIREN_GATE]==LOW);
  printf("PASS APP V2: %u verificacoes do setup/loop real com GPIO, Serial, menu, aneis e radio simulados\n",checks);
}
