/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10009e51 FUN_10009e51
 * Signature and identifiers may be inferred. Body: 10009e51-10009fb9
 * Decompiler message: 
 */

void __cdecl
FUN_10009e51(int param_1,uint param_2,int param_3,undefined4 param_4,undefined2 *param_5)

{
  ushort uVar1;
  ushort uVar2;
  uint local_28;
  undefined2 local_20 [4];
  uint auStack_18 [4];
  uint local_8;
  
  uVar2 = 0;
  local_8 = local_8 & 0xffff0000;
  while (uVar2 < param_2) {
    local_28 = 0;
    while ((local_28 < 8 && (uVar2 < param_2))) {
      if (uVar2 < *(ushort *)(param_3 + (local_8 & 0xffff) * 2)) {
        *(undefined1 *)((int)local_20 + local_28) = *(undefined1 *)((uint)uVar2 + param_1);
        *(ushort *)((int)auStack_18 + local_28 * 2) = uVar2;
        uVar2 = uVar2 + 1;
        local_28 = (uint)(ushort)((short)local_28 + 1);
      }
      else {
        uVar2 = uVar2 + 4;
        local_8 = CONCAT22(local_8._2_2_,(short)local_8 + 1);
      }
    }
    if (local_28 == 8) {
      for (uVar1 = 0; uVar1 < 2; uVar1 = uVar1 + 1) {
        FUN_10009a01(local_20,local_20,param_5);
      }
      for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1) {
        *(undefined1 *)((*(uint *)((int)auStack_18 + (uint)uVar1 * 2) & 0xffff) + param_1) =
             *(undefined1 *)((int)local_20 + (uint)uVar1);
      }
    }
  }
  return;
}

