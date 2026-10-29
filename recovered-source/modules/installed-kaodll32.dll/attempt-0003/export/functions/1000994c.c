/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000994c FUN_1000994c
 * Signature and identifiers may be inferred. Body: 1000994c-100099ca;100099d0-10009a00
 * Decompiler message: 
 */

uint __cdecl FUN_1000994c(ushort param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  local_18 = 0x10001;
  local_14 = 0;
  local_1c = 1;
  local_20 = (uint)param_1;
  if (param_1 < 2) {
    local_1c = (uint)param_1;
  }
  else {
    while( true ) {
      uVar3 = (int)local_18 % (int)local_20;
      iVar1 = (int)local_18 / (int)local_20;
      if (uVar3 == 0) break;
      local_18 = local_20;
      uVar2 = local_14 - local_1c * iVar1;
      local_14 = local_1c;
      local_20 = uVar3;
      local_1c = uVar2;
    }
    if ((int)local_1c < 0) {
      local_1c = local_1c + 0x10001;
    }
    local_1c = local_1c & 0xffff;
  }
  return local_1c;
}

