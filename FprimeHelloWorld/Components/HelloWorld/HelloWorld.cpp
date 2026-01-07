// ======================================================================
// \title  HelloWorld.cpp
// \author ryan
// \brief  cpp file for HelloWorld component implementation class
// ======================================================================

#include "FprimeHelloWorld/Components/HelloWorld/HelloWorld.hpp"
#include <mlpack.hpp>

namespace Components {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

HelloWorld ::HelloWorld(const char* const compName) : HelloWorldComponentBase(compName) {}

HelloWorld ::~HelloWorld() {}

// ----------------------------------------------------------------------
// Handler implementations for commands
// ----------------------------------------------------------------------

void HelloWorld ::SAY_HELLO_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, const Fw::CmdStringArg& greeting) {
    Fw::LogStringArg eventGreeting(greeting.toChar());

    // In order to generate a greeting, we will generate a random matrix,
    // perform PCA on it to reduce it to 1 dimension, then take the value.
    // This is a really useful idea.
    arma::mat data(10, 10, arma::fill::randu);
    mlpack::PCA<> pca;
    arma::mat outData;
    pca.Apply(data, outData, 5);

    std::ostringstream oss;
    oss << "  You get: " << data[0] << ".";
    eventGreeting += oss.str().c_str();

    this->log_ACTIVITY_HI_Hello(eventGreeting);
    this->tlmWrite_GreetingCount(++this->m_greetingCount);
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

}  // namespace Components
