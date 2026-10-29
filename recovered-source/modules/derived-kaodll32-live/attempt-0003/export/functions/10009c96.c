/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10009c96 FUN_10009c96
 * Signature and identifiers may be inferred. Body: 10009c96-10009cc5;10009ccb-10009cf1;10009cf7-10009d49
 * Decompiler message: 
 */

uint __cdecl FUN_10009c96(uint param_1,uint param_2)

{
  uint uVar1;
  undefined4 local_8;
  
  if ((param_1 & 0xffff) == 0) {
    local_8 = 1 - (param_2 & 0xffff) & 0xffff;
  }
  else if ((param_2 & 0xffff) == 0) {
    local_8 = 1 - (param_1 & 0xffff) & 0xffff;
  }
  else {
    uVar1 = (param_2 & 0xffff) * (param_1 & 0xffff);
    local_8 = (uVar1 & 0xffff) - (uVar1 >> 0x10);
    if ((int)local_8 < 1) {
      local_8 = local_8 + 0x10001;
    }
    local_8 = local_8 & 0xffff;
  }
  return local_8;
}

