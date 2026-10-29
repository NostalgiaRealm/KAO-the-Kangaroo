/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000198a FUN_1000198a
 * Signature and identifiers may be inferred. Body: 1000198a-10001ad1
 * Decompiler message: 
 */

ushort __cdecl FUN_1000198a(int param_1,uint param_2,int param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar7 = 0;
  uVar2 = 0;
  while (((*(short *)(param_1 + (uint)uVar7 * 2) != 0 && ((uint)uVar7 * 2 < param_2)) &&
         (param_2 != 0))) {
    uVar3 = *(ushort *)(param_1 + 2 + (uint)uVar7 * 2);
    uVar4 = *(ushort *)(param_1 + (uint)uVar7 * 2);
    uVar5 = *(ushort *)(param_1 + 6 + (uint)uVar7 * 2);
    uVar6 = *(ushort *)(param_1 + 4 + (uint)uVar7 * 2);
    uVar7 = uVar7 + 4;
    for (uVar1 = 0; (uint)uVar1 < (uint)((int)((uint)uVar5 * 0x10000 + -8 + (uint)uVar6) / 2);
        uVar1 = uVar1 + 1) {
      *(uint *)(param_3 + (uint)uVar2 * 4) =
           (*(ushort *)(param_1 + (uint)uVar7 * 2) & 0xfff) + (uint)uVar3 * 0x10000 + (uint)uVar4;
      uVar7 = uVar7 + 1;
      uVar2 = uVar2 + 1;
    }
  }
  *(undefined4 *)(param_3 + (uint)uVar2 * 4) = 0;
  FUN_10001ad2(param_3,(uint)uVar2);
  return uVar2;
}

