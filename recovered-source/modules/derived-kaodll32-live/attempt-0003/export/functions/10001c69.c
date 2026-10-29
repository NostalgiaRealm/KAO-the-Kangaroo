/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10001c69 FUN_10001c69
 * Signature and identifiers may be inferred. Body: 10001c69-10001cd6
 * Decompiler message: 
 */

int __cdecl FUN_10001c69(int param_1,int param_2,uint param_3,int param_4)

{
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0;
  local_10 = 0;
  local_8 = 0;
  while (local_c < param_3) {
    if (*(int *)(param_4 + local_10 * 4) == local_c + param_1) {
      local_c = local_c + 4;
      local_10 = local_10 + 1;
    }
    else {
      local_8 = local_8 + (uint)*(byte *)(local_c + param_2);
      local_c = local_c + 1;
    }
  }
  return local_8;
}

