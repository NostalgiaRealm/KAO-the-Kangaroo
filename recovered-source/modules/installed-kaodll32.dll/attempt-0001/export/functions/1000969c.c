/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000969c FUN_1000969c
 * Signature and identifiers may be inferred. Body: 1000969c-10009786
 * Decompiler message: 
 */

void __cdecl FUN_1000969c(int param_1,int param_2)

{
  uint uVar1;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  for (local_8 = 0; local_8 < 8; local_8 = local_8 + 1) {
    *(undefined2 *)(param_2 + local_8 * 2) = *(undefined2 *)(param_1 + local_8 * 2);
  }
  for (; local_8 < 10; local_8 = local_8 + 1) {
    uVar1 = (int)(local_8 + 1U) >> 0x1f;
    if (((local_8 + 1U ^ uVar1) - uVar1 & 7 ^ uVar1) == uVar1) {
      local_c = local_8 + -0xf;
    }
    else {
      local_c = local_8 + -7;
    }
    uVar1 = (int)(local_8 + 2U) >> 0x1f;
    if ((int)(((local_8 + 2U ^ uVar1) - uVar1 & 7 ^ uVar1) - uVar1) < 2) {
      local_10 = local_8 + -0xe;
    }
    else {
      local_10 = local_8 + -6;
    }
    *(ushort *)(param_2 + local_8 * 2) =
         (ushort)((int)(uint)*(ushort *)(param_2 + local_10 * 2) >> 7) |
         *(short *)(param_2 + local_c * 2) << 9;
  }
  return;
}

