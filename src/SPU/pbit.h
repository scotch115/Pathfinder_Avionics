/***********************************************************************************************/
/*********************************** Power-on Built In Test   **********************************/
/***********************************************************************************************/
void preCheck() {
  // if (!SD.begin(CS)) {
  //   Serial.println("SD Card initialization failed!");
  //   while (true);
  // }
  while(!Serial) {}
  
  Serial.println("+-----------------+");
  Serial.println("| FLIGHT CONFIG   |");
  Serial.println("+-----------------+");
  Serial.print("| debug_state : ");Serial.print(debug_state);Serial.println(" |");
  Serial.print("| mute        : ");Serial.print(mute);Serial.println(" |");
  Serial.print("| CLK_Enable  : ");Serial.print(clock_enable);Serial.println(" |");
  Serial.print("| TELEMETRY   : ");Serial.print(TELEMETRY);Serial.println(" |");
  Serial.print("| FIN_TEST    : ");Serial.print(FIN_TEST);Serial.println(" |");
  Serial.print("| PYRO_CH1    : ");Serial.print(PYRO1);Serial.println(" |");
  Serial.print("| RCS ACTIVE  : ");Serial.print(RCS);Serial.println(" |");
  Serial.println("+-----------------+");

  #if (TELEMETRY == 1) 
    Serial.println("Starting LoRa radio check");

    if (!SPU_rf69.initialize(RF69_FREQ, SPU_ID, NETWORK_ID)) {
      Serial.println("LoRa radio init FAIL");
      Serial.println("Check radio config and inspect all wiring and physical connections!");
      while (1);
    } else {
      Serial.println("LoRa radio init SUCCESS");
    }

    // SPU_rf69.writeReg(REG_FDEVMSB, RF_FDEVMSB_50000);
    // SPU_rf69.writeReg(REG_FDEVLSB, RF_FDEVLSB_50000);

    SPU_rf69.setHighPower();

    #ifdef RF69_FREQ_EXACT
      MPU_rf69.setFrequency(RF69_FREQ_EXACT);
    #endif

    // DEBUG TESTING: Try disabling encryption
    // SPU_rf69.encrypt(RF_ENCRYPT_KEY);

    SPU_rf69.setMode(3); // set radio mode to RX
    SPU_rf69.receiveDone(); // enable RX mode?

    Serial.println("LoRa radio initialized!");

  #endif

  // Wait for serial to be available if board is in 'DEBUG' mode
  // if (debug_state == 1) {
  //   while (!Serial) {
  //   }
  // }

  Serial.println("PBIT Complete! Waiting for radio packet.");
}
