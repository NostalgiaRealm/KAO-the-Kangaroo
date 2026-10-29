/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00472270 reviewed_ilt_target_00472270
 * Signature and identifiers may be inferred. Body: 00472270-00472329
 * Decompiler message: 
 */

undefined4 * __thiscall reviewed_ilt_target_00472270(int param_1,byte *param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  byte *_Str2;
  undefined4 *puVar5;
  bool bVar6;
  int iStack_4;
  
  iVar4 = 0;
  iVar2 = *(int *)(param_1 + 0x18);
  iStack_4 = 0;
  if (0 < *(int *)(iVar2 + 4)) {
    do {
      puVar5 = (undefined4 *)(*(int *)(iVar2 + 8) + iVar4);
      _Str2 = (byte *)*puVar5;
      pbVar3 = param_2;
      if (*(int *)(param_1 + 0x10) == 0) {
        do {
          bVar1 = *pbVar3;
          bVar6 = bVar1 < *_Str2;
          if (bVar1 != *_Str2) {
LAB_004722cb:
            iVar2 = (1 - (uint)bVar6) - (uint)(bVar6 != 0);
            goto LAB_004722d0;
          }
          if (bVar1 == 0) break;
          bVar1 = pbVar3[1];
          bVar6 = bVar1 < _Str2[1];
          if (bVar1 != _Str2[1]) goto LAB_004722cb;
          _Str2 = _Str2 + 2;
          pbVar3 = pbVar3 + 2;
        } while (bVar1 != 0);
        iVar2 = 0;
      }
      else {
        iVar2 = __strcmpi((char *)param_2,(char *)_Str2);
      }
LAB_004722d0:
      if (iVar2 == 0) {
        puVar5[2] = 1;
        return puVar5;
      }
      iVar2 = *(int *)(param_1 + 0x18);
      iStack_4 = iStack_4 + 1;
      iVar4 = iVar4 + 0xc;
    } while (iStack_4 < *(int *)(iVar2 + 4));
  }
  if (param_3 != 0) {
    thunk_FUN_0042ec60(s__s__key___s____s__not_found__004dc5cc,*(undefined4 *)(param_1 + 0xc),
                       *(undefined4 *)(*(int *)(param_1 + 0x18) + 0xc),param_2);
  }
  return (undefined4 *)0x0;
}

