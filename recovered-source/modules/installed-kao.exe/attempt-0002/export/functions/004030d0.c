/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030d0 thunk_FUN_00430770
 * Signature and identifiers may be inferred. Body: 004030d0-004030d4
 * Decompiler message: 
 */

void thunk_FUN_00430770(void)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  uint uVar5;
  
  DAT_00526210 = thunk_FUN_0049a540(DAT_00635798 * 0x50,0x224,
                                    s_C__Tate_Tatuator_denis_asrc_demw_004d0604);
  uVar5 = 0;
  if (DAT_00635798 != 0) {
    piVar4 = (int *)(DAT_00635794 + 0x1c);
    puVar3 = (undefined4 *)(DAT_00526210 + 0xc);
    do {
      puVar3[2] = 1;
      uVar1 = piVar4[6];
      puVar3[-1] = 0;
      puVar3[-3] = ~uVar1 >> 6 & 1;
      *puVar3 = 0;
      puVar3[-2] = 0xffffffff;
      iVar2 = *piVar4;
      if (((iVar2 == 0) || (iVar2 == 1)) || (iVar2 == 2)) {
        puVar3[3] = 0;
        puVar3[4] = 0;
        puVar3[5] = 0;
      }
      else {
        if ((piVar4[6] & 0x2000U) != 0) {
          puVar3[0x10] = 0;
          puVar3[0xf] = 0;
          puVar3[0xc] = 0;
          puVar3[0xb] = 0;
          puVar3[0xe] = 0;
          puVar3[0xd] = 0;
          puVar3[2] = 0;
        }
        puVar3[6] = piVar4[0x47];
        puVar3[7] = piVar4[0x48];
        puVar3[8] = piVar4[0x49];
        puVar3[9] = piVar4[0x5e];
        iVar2 = piVar4[0x5f];
        *(undefined2 *)((int)puVar3 + 0x2a) = 6;
        *(short *)(puVar3 + 10) = (short)iVar2;
      }
      puVar3 = puVar3 + 0x14;
      piVar4 = piVar4 + 0x80;
      uVar5 = uVar5 + 1;
    } while (uVar5 < DAT_00635798);
  }
  return;
}

