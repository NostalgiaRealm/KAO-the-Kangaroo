/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b6c thunk_FUN_00474830
 * Signature and identifiers may be inferred. Body: 00402b6c-00402b70
 * Decompiler message: 
 */

void thunk_FUN_00474830(undefined4 param_1,undefined4 param_2,float param_3)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uStack_c;
  float fStack_8;
  undefined4 uStack_4;
  
  iVar2 = 0;
  if (0 < DAT_00513c30) {
    pcVar3 = &DAT_00513ca0;
    do {
      if (((*pcVar3 != '\x05') && (*pcVar3 != -1)) && (*(int *)(pcVar3 + 0x188) != 0)) {
        uStack_c = *(undefined4 *)(pcVar3 + -0x58);
        uStack_4 = *(undefined4 *)(pcVar3 + -0x50);
        fStack_8 = *(float *)(pcVar3 + -0x54) + param_3;
        iVar1 = thunk_FUN_004920f0(param_1,param_2,&uStack_c,0x42200000);
        if (iVar1 != 0) {
          *pcVar3 = '\x05';
          thunk_FUN_00409560(4,pcVar3 + -0x60);
          thunk_FUN_00409560(7,pcVar3 + -0x60);
          pcVar3[0x24c] = '\x01';
          pcVar3[0x24d] = '\0';
          pcVar3[0x24e] = '\0';
          pcVar3[0x24f] = '\0';
        }
      }
      iVar2 = iVar2 + 1;
      pcVar3 = pcVar3 + 0x2e0;
    } while (iVar2 < DAT_00513c30);
  }
  return;
}

