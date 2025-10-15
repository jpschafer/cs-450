#ifndef _USR_INPT_HANDLR
#define _USR_INPT_HANDLR

/**

*/
void init_commhand();
/*
  Procedure..: handleInput
  Description..: Parse user input and run appropriate function or print error code to user
  Params..: input-User input string to be parsed
*/
int handleInput(const char *input);

#endif
