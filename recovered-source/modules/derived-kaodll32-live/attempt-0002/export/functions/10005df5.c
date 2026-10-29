/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005df5 FUN_10005df5
 * Signature and identifiers may be inferred. Body: 10005df5-10005f01
 * Decompiler message: 
 */

void __cdecl FUN_10005df5(undefined4 param_1,LPCSTR param_2,int param_3)

{
  int local_c;
  int local_8;
  
  if (DAT_1001595c == 0) {
    DAT_100198c8 = param_1;
    FUN_10005a18(param_2,&DAT_1001593c,&DAT_10015948,&DAT_1001594c);
    DAT_1001595c = (uint)(DAT_1001593c != 0);
    if (DAT_1001595c != 0) {
      FUN_10005971(&DAT_10015940,&DAT_10015944);
      if (param_3 == 0) {
        local_8 = (DAT_10015940 - DAT_10015948) / 2;
        local_c = (DAT_10015944 - DAT_1001594c) / 2;
      }
      if (param_3 == 1) {
        local_8 = DAT_10015940 - DAT_10015948;
        local_c = DAT_10015944 - DAT_1001594c;
      }
      FUN_10005d93(local_8,local_c,DAT_10015948,DAT_1001594c);
    }
  }
  return;
}

