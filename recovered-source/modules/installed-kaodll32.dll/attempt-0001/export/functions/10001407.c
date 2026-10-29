/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10001407 FUN_10001407
 * Signature and identifiers may be inferred. Body: 10001407-10001431;10001433-1000143b;1000154d-10001576;10001578-10001580;100015ac-100015ef;100015f1-100015f9;10001616-10001626
 * Decompiler message: 
 */

/* WARNING: Instruction at (ram,0x10001435) overlaps instruction at (ram,0x10001434)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * FUN_10001407(undefined4 param_1,int param_2)

{
  char *pcVar1;
  char local_78 [100];
  char local_14 [16];
  
  if (param_2 == 1) {
    _DAT_100155d4 = param_1;
    return s_kao_exe_100120a2;
  }
  if (param_2 == 0) {
    pcVar1 = (char *)(uint)DAT_100155d8;
    if (pcVar1 != (char *)0x0) {
      DAT_100155d8 = 0;
      return pcVar1;
    }
    FUN_100035d7();
    if (DAT_100155e0 != '\0') {
      _sprintf(local_78,s_Please_insert_the_original_CD_RO_100155fc);
      _sprintf(local_14,s_Error_10015628);
      return local_78;
    }
  }
  return (char *)0x1;
}

