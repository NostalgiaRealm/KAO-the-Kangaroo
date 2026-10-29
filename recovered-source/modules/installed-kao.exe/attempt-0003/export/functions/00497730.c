/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00497730 FUN_00497730
 * Signature and identifiers may be inferred. Body: 00497730-0049789d
 * Decompiler message: 
 */

void FUN_00497730(int param_1,int param_2)

{
  byte bVar1;
  bool bVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 uStack_48;
  short sStack_44;
  short sStack_42;
  short sStack_40;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_4;
  
  if (param_2 != 0) {
    puVar4 = (undefined4 *)(param_1 + 4);
    do {
      if ((*(byte *)((int)puVar4 + 0x69) & 1) != 0) {
        DAT_00632cc4 = DAT_00632cc4 + 1;
        bVar1 = *(byte *)((int)puVar4 + 0x69);
        if ((bVar1 & 0x40) == 0) {
          puVar3 = &uStack_48;
          uStack_14 = *puVar4;
          uStack_10 = puVar4[1];
          uStack_c = puVar4[2];
          if ((bVar1 & 8) == 0) {
            sStack_44 = *(short *)(puVar4 + 3);
          }
          else {
            sStack_44 = -(short)DAT_0057d774;
          }
          if ((bVar1 & 0x10) == 0) {
            sStack_42 = *(short *)((int)puVar4 + 0xe);
          }
          else {
            sStack_42 = -DAT_0057d774._2_2_;
          }
          if ((bVar1 & 0x20) == 0) {
            sStack_40 = *(short *)(puVar4 + 4);
          }
          else {
            sStack_40 = -DAT_0057d778;
          }
          uStack_4 = puVar4[7];
          uStack_48 = 0x24;
        }
        else {
          puVar3 = puVar4 + 8;
        }
        if ((((puVar4[5] & 0xff000000) == 0xff000000) && (*(char *)(puVar4 + 0x1a) == '\x02')) ||
           (*(char *)(puVar4 + 0x1a) == '\0')) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        if (*(int *)(puVar4[-1] + 0x2c) != -1) {
          thunk_FUN_00494c90(*(int *)(puVar4[-1] + 0x2c));
        }
        (*DAT_005ccda8)(5,*(undefined1 *)(puVar4 + 0x1a));
        thunk_FUN_00415c80(puVar4[-1],(*(byte *)((int)puVar4 + 0x69) & 4) >> 2);
        if (bVar2) {
          (*DAT_005ccda8)(1,1);
        }
        thunk_FUN_00415d70(puVar4[-1],puVar3,0,puVar4[5]);
        if (bVar2) {
          (*DAT_005ccda8)(1,0);
        }
      }
      puVar4 = puVar4 + 0x1c;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

