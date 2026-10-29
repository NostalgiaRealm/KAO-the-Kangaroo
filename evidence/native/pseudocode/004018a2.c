// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004018a2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004578e0(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  float10 fVar4;
  float fStack_4c;
  float fStack_48;
  undefined4 uStack_44;
  undefined1 auStack_40 [64];
  
  if (DAT_0055aac0 != 0) {
    if (DAT_0055aac0 == 1) {
      if (DAT_0055aac4 < (uint)(DAT_00557d3c - DAT_0055aac8)) {
        DAT_0055aac0 = 0;
      }
    }
    else if ((DAT_0055aac0 == 2) && (DAT_0055aac4 < (uint)(DAT_00557d3c - DAT_0055aac8))) {
      DAT_0055aac0 = 0;
    }
    iVar2 = DAT_0055aacc * 0xc0;
    puVar3 = (undefined4 *)(&DAT_0055a940 + iVar2);
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccda8)(1,0);
    (*DAT_005ccda8)(2,8);
    iVar1 = DAT_0055aacc;
    fVar4 = (float10)FUN_004b4ac0();
    fVar4 = fVar4 * (float10)_DAT_004c775c + (float10)_DAT_004c7758;
    if (iVar1 == 0) {
      fVar4 = fVar4 * (float10)_DAT_004c7754;
    }
    fStack_4c = (float)fVar4;
    fStack_48 = (float)fVar4;
    uStack_44 = 0;
    thunk_FUN_0042cb20(auStack_40,&DAT_004cde7c);
    thunk_FUN_0042cef0(auStack_40,&DAT_004d5ce4 + DAT_0055aacc * 0xc);
    thunk_FUN_0042cce0(auStack_40,&fStack_4c);
    thunk_FUN_0042cef0(auStack_40,&DAT_004d5cfc);
    thunk_FUN_00494f00(*(undefined4 *)(&DAT_0055a958 + iVar2),*(undefined4 *)(&DAT_0055a950 + iVar2)
                       ,auStack_40,*puVar3);
    thunk_FUN_00415540(puVar3,0xff000000);
    thunk_FUN_00413f60(puVar3,0,0xff,3);
  }
  return;
}


