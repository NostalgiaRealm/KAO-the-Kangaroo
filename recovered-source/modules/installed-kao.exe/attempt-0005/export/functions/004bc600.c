/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bc600 gap_routine_004bc600
 * Signature and identifiers may be inferred. Body: 004b5d46-004b5d62;004bc600-004bc610;004bc61e-004bc66d;004bc673-004bc677
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

unkbyte10 __fastcall gap_routine_004bc600(undefined4 param_1)

{
  int iVar1;
  byte extraout_DL;
  byte extraout_DL_00;
  byte bVar2;
  int unaff_EBP;
  float10 fVar3;
  unkbyte10 Var4;
  float10 in_ST1;
  unkbyte10 extraout_ST1;
  unkbyte10 extraout_ST1_00;
  float10 extraout_ST1_01;
  
  *(undefined1 *)(unaff_EBP + -0x90) = 0xfe;
  if ((char)((uint)param_1 >> 8) != '\0') {
    iVar1 = func_0x004bc7a1();
    if (iVar1 == 0) {
      Var4 = _DAT_004e0760;
      if (*(char *)(unaff_EBP + -0x90) < '\x01') {
        *(undefined1 *)(unaff_EBP + -0x90) = 1;
      }
      return Var4;
    }
    in_ST1 = ABS(extraout_ST1_01);
  }
  log2(in_ST1);
  fVar3 = (float10)FUN_004bc75e();
  fVar3 = (float10)1 + fVar3;
  bVar2 = extraout_DL;
  Var4 = extraout_ST1;
  if ((*(byte *)(unaff_EBP + -0x9f) & 1) != 0) {
    if (DAT_00647bb8 == 1) {
      fVar3 = (float10)FUN_004b69a1();
      bVar2 = extraout_DL_00;
      Var4 = extraout_ST1_00;
    }
    else {
      fVar3 = (float10)1 / fVar3;
    }
  }
  if ((bVar2 & 0x40) == 0) {
    fscale(fVar3,Var4);
  }
  Var4 = FUN_004b5c98();
  return Var4;
}

