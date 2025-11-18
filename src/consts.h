

#define DEBUG

#ifdef DEBUG
#define DEBUG_TRACE(s) { Serial.println(s); }
#else
#define DEBUG_TRACE(s) { (void)0; }
#endif