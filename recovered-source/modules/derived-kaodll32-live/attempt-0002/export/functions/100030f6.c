/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100030f6 FUN_100030f6
 * Signature and identifiers may be inferred. Body: 100030f6-10003170
 * Decompiler message: 
 */

void __cdecl FUN_100030f6(int param_1,int param_2)

{
  undefined4 local_8;
  
  if (param_1 == 1) {
    DAT_100157b0 = 0;
    for (local_8 = 0; local_8 < 0xc; local_8 = local_8 + 2) {
      DAT_100157b0 = DAT_100157b0 + (uint)*(byte *)(local_8 + 0x15 + param_2);
    }
    DAT_100157b0 = DAT_100157b0 + DAT_1001589c + -1;
  }
  else if (DAT_100157b0 != DAT_1001579c) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return;
}

