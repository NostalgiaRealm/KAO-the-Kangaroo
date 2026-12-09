/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402671 thunk_FUN_00440450
 * Signature and identifiers may be inferred. Body: 00402671-00402675
 * Decompiler message: 
 */

int thunk_FUN_00440450(byte *param_1)

{
  byte bVar1;
  undefined4 uVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  undefined4 *puVar7;
  bool bVar8;
  
  iVar5 = 0;
  if (0 < DAT_0054c060) {
    puVar7 = &DAT_005435b0;
    do {
      pbVar3 = (byte *)*puVar7;
      pbVar6 = param_1;
      do {
        bVar1 = *pbVar3;
        bVar8 = bVar1 < *pbVar6;
        if (bVar1 != *pbVar6) {
LAB_0044048e:
          iVar4 = (1 - (uint)bVar8) - (uint)(bVar8 != 0);
          goto LAB_00440493;
        }
        if (bVar1 == 0) break;
        bVar1 = pbVar3[1];
        bVar8 = bVar1 < pbVar6[1];
        if (bVar1 != pbVar6[1]) goto LAB_0044048e;
        pbVar3 = pbVar3 + 2;
        pbVar6 = pbVar6 + 2;
      } while (bVar1 != 0);
      iVar4 = 0;
LAB_00440493:
      if (iVar4 == 0) {
        return iVar5;
      }
      iVar5 = iVar5 + 1;
      puVar7 = puVar7 + 2;
    } while (iVar5 < DAT_0054c060);
  }
  if (0x3ff < DAT_0054c060) {
    thunk_FUN_0042ec60(s_FATAL__Too_many_Bool_symbols__004d22ec);
  }
  uVar2 = thunk_FUN_0049a270(param_1,0x651,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
  (&DAT_005435b0)[DAT_0054c060 * 2] = uVar2;
  iVar5 = DAT_0054c060;
  DAT_0054c060 = DAT_0054c060 + 1;
  return iVar5;
}

