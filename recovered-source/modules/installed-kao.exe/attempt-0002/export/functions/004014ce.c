/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014ce thunk_FUN_0040f180
 * Signature and identifiers may be inferred. Body: 004014ce-004014d2
 * Decompiler message: 
 */

void thunk_FUN_0040f180(float *param_1,float *param_2,int param_3)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar3 = 0;
  if (0 < DAT_00513c30) {
    puVar2 = &DAT_00513d80;
    do {
      thunk_FUN_0043ca00(iVar3,puVar2[-0x31],puVar2[-0x30]);
      thunk_FUN_004a3ca0(puVar2[-0x31],puVar2[-0x30]);
      thunk_FUN_004a3ab0(&fStack_c,iVar3);
      fStack_18 = fStack_c;
      fStack_14 = fStack_8;
      fStack_10 = fStack_4;
      thunk_FUN_00466840(&fStack_18,&fStack_18,0);
      if ((((*param_1 <= fStack_18) && (fStack_18 <= *param_2)) && (param_1[1] <= fStack_14)) &&
         (((fStack_14 <= param_2[1] && (param_1[2] <= fStack_10)) && (fStack_10 <= param_2[2])))) {
        if (param_3 == 0) {
          uVar1 = *puVar2 | 0x20;
        }
        else {
          uVar1 = *puVar2 & 0xffffffdf;
        }
        *puVar2 = uVar1;
      }
      iVar3 = iVar3 + 1;
      puVar2 = puVar2 + 0xb8;
    } while (iVar3 < DAT_00513c30);
  }
  return;
}

