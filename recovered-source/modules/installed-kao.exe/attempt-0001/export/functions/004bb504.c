/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bb504 FUN_004bb504
 * Signature and identifiers may be inferred. Body: 004bb504-004bb559
 * Decompiler message: 
 */

void FUN_004bb504(undefined **param_1)

{
  CallDLL(param_1[4],0,0x8000);
  if ((undefined **)PTR_LOOP_004e2ea8 == param_1) {
    PTR_LOOP_004e2ea8 = param_1[1];
  }
  if (param_1 != &PTR_LOOP_004e0e88) {
    *(undefined **)param_1[1] = *param_1;
    *(undefined **)(*param_1 + 4) = param_1[1];
    CallDLL(DAT_00648118,0,param_1);
    return;
  }
  DAT_004e0e98 = 0xffffffff;
  return;
}

