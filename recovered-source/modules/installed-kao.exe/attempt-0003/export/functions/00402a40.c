/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a40 thunk_FUN_00472ac0
 * Signature and identifiers may be inferred. Body: 00402a40-00402a44
 * Decompiler message: 
 */

undefined4 __thiscall thunk_FUN_00472ac0(int param_1,byte *param_2,undefined4 param_3)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  byte *_Str2;
  undefined4 *puVar6;
  bool bVar7;
  int iStack_8;
  
  iVar5 = 0;
  iVar4 = *(int *)(param_1 + 0x14);
  iStack_8 = 0;
  iVar2 = *(int *)(param_1 + 0x18);
  if (0 < *(int *)(iVar2 + 4)) {
    do {
      puVar6 = (undefined4 *)(*(int *)(iVar2 + 8) + iVar5);
      _Str2 = (byte *)*puVar6;
      pbVar3 = param_2;
      if (*(int *)(param_1 + 0x10) == 0) {
        do {
          bVar1 = *pbVar3;
          bVar7 = bVar1 < *_Str2;
          if (bVar1 != *_Str2) {
LAB_00472b2b:
            iVar2 = (1 - (uint)bVar7) - (uint)(bVar7 != 0);
            goto LAB_00472b30;
          }
          if (bVar1 == 0) break;
          bVar1 = pbVar3[1];
          bVar7 = bVar1 < _Str2[1];
          if (bVar1 != _Str2[1]) goto LAB_00472b2b;
          _Str2 = _Str2 + 2;
          pbVar3 = pbVar3 + 2;
        } while (bVar1 != 0);
        iVar2 = 0;
      }
      else {
        iVar2 = __strcmpi((char *)param_2,(char *)_Str2);
      }
LAB_00472b30:
      if (iVar2 == 0) {
        puVar6[2] = 1;
        if (puVar6 == (undefined4 *)0x0) {
          return 0;
        }
        iVar4 = FUN_004b361a(puVar6[1],&DAT_004dc6e4,param_3);
        if (iVar4 == 0) {
          thunk_FUN_0042ec60(s__s__invalid_dword_value___s__for_004dc6b0,
                             *(undefined4 *)(param_1 + 0xc),*puVar6,puVar6[1]);
        }
        return 1;
      }
      iVar2 = *(int *)(param_1 + 0x18);
      iStack_8 = iStack_8 + 1;
      iVar5 = iVar5 + 0xc;
    } while (iStack_8 < *(int *)(iVar2 + 4));
  }
  if (iVar4 != 0) {
    return 0;
  }
  thunk_FUN_0042ec60(s__s__key___s____s__not_found__004dc5cc,*(undefined4 *)(param_1 + 0xc),
                     *(undefined4 *)(*(int *)(param_1 + 0x18) + 0xc),param_2);
  return 0;
}

