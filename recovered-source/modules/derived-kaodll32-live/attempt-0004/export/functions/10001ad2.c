/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10001ad2 FUN_10001ad2
 * Signature and identifiers may be inferred. Body: 10001ad2-10001b77
 * Decompiler message: 
 */

void __cdecl FUN_10001ad2(int param_1,uint param_2)

{
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  if (param_2 != 0) {
    for (local_10 = 0; local_10 < param_2 - 1; local_10 = local_10 + 1) {
      local_8 = *(uint *)(param_1 + local_10 * 4);
      local_c = local_10;
      while (local_c = local_c + 1, local_c < param_2) {
        if (*(uint *)(param_1 + local_c * 4) < local_8) {
          *(undefined4 *)(param_1 + local_10 * 4) = *(undefined4 *)(param_1 + local_c * 4);
          *(uint *)(param_1 + local_c * 4) = local_8;
          local_8 = *(uint *)(param_1 + local_10 * 4);
        }
      }
    }
  }
  return;
}

