/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00472440 FUN_00472440
 * Signature and identifiers may be inferred. Body: 00472440-004725fa
 * Decompiler message: 
 */

undefined4 __thiscall FUN_00472440(int param_1,byte *param_2,uint *param_3)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  byte *_Str2;
  undefined4 *puVar5;
  bool bVar6;
  int local_18;
  uint local_14;
  int local_10;
  uint local_c;
  uint local_8;
  uint local_4;
  
  iVar4 = 0;
  local_10 = 0;
  local_4 = (uint)(*(int *)(param_1 + 0x14) == 0);
  iVar2 = *(int *)(param_1 + 0x18);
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
LAB_004724ab:
            iVar2 = (1 - (uint)bVar6) - (uint)(bVar6 != 0);
            goto LAB_004724b0;
          }
          if (bVar1 == 0) break;
          bVar1 = pbVar3[1];
          bVar6 = bVar1 < _Str2[1];
          if (bVar1 != _Str2[1]) goto LAB_004724ab;
          _Str2 = _Str2 + 2;
          pbVar3 = pbVar3 + 2;
        } while (bVar1 != 0);
        iVar2 = 0;
      }
      else {
        iVar2 = __strcmpi((char *)param_2,(char *)_Str2);
      }
LAB_004724b0:
      if (iVar2 == 0) {
        puVar5[2] = 1;
        if (puVar5 == (undefined4 *)0x0) {
          return 0;
        }
        iVar2 = FUN_004b361a(puVar5[1],s__i___i___i___i_004dc624,&local_14,&local_8,&local_c,
                             &local_18);
        if (iVar2 == 1) {
          *param_3 = local_14;
          return 1;
        }
        if (iVar2 == 3) {
          local_18 = 0xff;
        }
        if (((((((int)local_14 < 0) || (0xff < (int)local_14)) || ((int)local_8 < 0)) ||
             ((0xff < (int)local_8 || ((int)local_c < 0)))) ||
            ((0xff < (int)local_c || ((local_18 < 0 || (0xff < local_18)))))) ||
           ((iVar2 != 3 && (iVar2 != 4)))) {
          thunk_FUN_0042ec60(s__s__invalid_color_value___s__for_004dc5f0,
                             *(undefined4 *)(param_1 + 0xc),puVar5[1],*puVar5);
        }
        *param_3 = ((local_18 << 8 | local_14) << 8 | local_8) << 8 | local_c;
        return 1;
      }
      iVar2 = *(int *)(param_1 + 0x18);
      local_10 = local_10 + 1;
      iVar4 = iVar4 + 0xc;
    } while (local_10 < *(int *)(iVar2 + 4));
  }
  if (local_4 == 0) {
    return 0;
  }
  thunk_FUN_0042ec60(s__s__key___s____s__not_found__004dc5cc,*(undefined4 *)(param_1 + 0xc),
                     *(undefined4 *)(*(int *)(param_1 + 0x18) + 0xc),param_2);
  return 0;
}

