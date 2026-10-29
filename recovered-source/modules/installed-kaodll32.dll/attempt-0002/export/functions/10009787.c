/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10009787 FUN_10009787
 * Signature and identifiers may be inferred. Body: 10009787-1000994b
 * Decompiler message: 
 */

void __cdecl FUN_10009787(ushort *param_1,ushort *param_2)

{
  ushort *puVar1;
  uint uVar2;
  ushort *local_28;
  int local_24;
  ushort *local_20;
  ushort local_1c [6];
  undefined2 local_10;
  short local_e;
  short local_c;
  undefined2 local_a;
  ushort *local_8;
  
  local_28 = param_2;
  local_8 = local_1c;
  uVar2 = FUN_1000994c(*param_1);
  local_10 = (undefined2)uVar2;
  local_e = -param_1[1];
  local_c = -param_1[2];
  uVar2 = FUN_1000994c(param_1[3]);
  local_a = (undefined2)uVar2;
  local_20 = param_1 + 4;
  for (local_24 = 0; puVar1 = local_20, -1 < local_24; local_24 = local_24 + -6) {
    local_1c[local_24 + 4] = *local_20;
    local_1c[local_24 + 5] = local_20[1];
    uVar2 = FUN_1000994c(local_20[2]);
    local_1c[local_24] = (ushort)uVar2;
    if (local_24 == 0) {
      local_1c[1] = -local_20[3];
      local_1c[2] = -local_20[4];
    }
    else {
      local_1c[local_24 + 2] = -local_20[3];
      local_1c[local_24 + 1] = -local_20[4];
    }
    local_20 = local_20 + 5;
    uVar2 = FUN_1000994c(*local_20);
    local_1c[local_24 + 3] = (ushort)uVar2;
    local_20 = puVar1 + 6;
  }
  for (local_24 = 0; local_24 < 10; local_24 = local_24 + 1) {
    *local_28 = *local_8;
    local_28 = local_28 + 1;
    *local_8 = 0;
    local_8 = local_8 + 1;
  }
  return;
}

