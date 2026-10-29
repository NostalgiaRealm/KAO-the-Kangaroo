/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402743 thunk_FUN_00445890
 * Signature and identifiers may be inferred. Body: 00402743-00402747
 * Decompiler message: 
 */

void thunk_FUN_00445890(int param_1,short *param_2)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  ushort *puVar5;
  ushort *puVar6;
  ushort *puVar7;
  uint uStack_c;
  int iStack_8;
  
  puVar5 = (ushort *)(param_2 + 1);
  uStack_c = 0;
  if (*param_2 != 0) {
    iStack_8 = (ushort)(*param_2 - 1) + 1;
    do {
      puVar6 = (ushort *)
               ((uStack_c & 0xffff) * *(int *)(param_1 + 0x410) + *(int *)(param_1 + 0x408));
      while( true ) {
        while( true ) {
          while( true ) {
            uVar1 = *puVar5;
            uVar2 = (uint)uVar1;
            puVar5 = puVar5 + 1;
            uVar3 = uVar2 & 0xc000;
            if (uVar3 != 0xc000) break;
            uStack_c = uStack_c - uVar2;
            puVar6 = (ushort *)
                     ((uStack_c & 0xffff) * *(int *)(param_1 + 0x410) + *(int *)(param_1 + 0x408));
          }
          if (uVar3 != 0x8000) break;
          *(char *)(*(int *)(param_1 + 0x410) + -1 + (int)puVar6) = (char)uVar1;
        }
        if (uVar3 != 0x4000) break;
        thunk_FUN_0042ec60(s_flxplay__fli_ss2__invalid_option_004d2ad8);
      }
      for (; uVar2 != 0; uVar2 = uVar2 - 1) {
        uVar3 = (uint)*(byte *)((int)puVar5 + 1);
        puVar6 = (ushort *)((int)puVar6 + (uint)(byte)*puVar5);
        puVar7 = puVar5 + 1;
        if ((*(byte *)((int)puVar5 + 1) & 0x80) == 0) {
          for (; puVar5 = puVar7, uVar3 != 0; uVar3 = uVar3 - 1) {
            *puVar6 = *puVar5;
            puVar6 = puVar6 + 1;
            puVar7 = puVar5 + 1;
          }
        }
        else {
          uVar1 = puVar5[1];
          uVar3 = 0x100 - uVar3;
          puVar5 = puVar5 + 2;
          if (uVar3 != 0) {
            puVar7 = puVar6;
            for (uVar4 = uVar3 >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
              *(uint *)puVar7 = CONCAT22(uVar1,uVar1);
              puVar7 = puVar7 + 2;
            }
            puVar6 = puVar6 + uVar3;
            for (uVar3 = (uint)((uVar3 & 1) != 0); uVar3 != 0; uVar3 = uVar3 - 1) {
              *puVar7 = uVar1;
              puVar7 = puVar7 + 1;
            }
          }
        }
      }
      uStack_c = uStack_c + 1;
      iStack_8 = iStack_8 + -1;
    } while (iStack_8 != 0);
  }
  return;
}

