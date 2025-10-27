#pragma once
#include <memory>
#include <vector>
#include <string>
#include <utility>
#include <iostream>

class Block;

struct InputPortInfo {
    std::string type;
    Block* foreignBlock;
    int foreignPortId;

    void print(std::ostream &os);
};

class Block {
protected:
    int id_;
    int out_count_ = 0;
    bool has_state_ = false;
    const char* type_;
    std::vector<InputPortInfo> inputs;
    void printStateVar(std::ostream &os) { os << "Block_" << id_ << "_" << type_ << "_state"; }
public:
    Block(int id, const char* type) : 
        id_(id), 
        type_(type) {};
    int id() { return id_; };
    const char* type() { return type_; };
    void printInfo();
    int addInput(const char* portType, Block* foreignBlock, int foreignPortId);
    void printOutVar(std::ostream &os, int port) { os << "Block_" << id_ << "_" << type_ << "_out" << port; }
    virtual int getOutputId(const char* portType) { return 0; }
    virtual void pushDeps(std::vector<std::pair<int, int>> &deps);
    virtual void check() {};

    virtual void juliaEvoluteStateExpression(std::ostream &os) {}
    virtual void juliaComputeOutputExpression(std::ostream &os, int port) {}

    virtual void juliaInitState(std::ostream &os) {};
    virtual void juliaComputeOutput(std::ostream &os);
    virtual void juliaEvoluteState(std::ostream &os);
};

class StatefullBlock: public Block {
protected:
    const char* julia_init_state_;
public:
    StatefullBlock(int id, const char* type, const char* julia_init_state);
    virtual void pushDeps(std::vector<std::pair<int, int>> &deps) override;
    virtual void juliaComputeOutputExpression(std::ostream &os, int port) override;
    virtual void juliaInitState(std::ostream &os) override; 
};

class WorkspaceTo: public Block 
{
public:
    WorkspaceTo(int id);  
};

struct WorkspaceFrom: public Block 
{
    WorkspaceFrom(int id); 
    virtual void juliaComputeOutputExpression(std::ostream &os, int port) override;
};

struct Clock: public Block 
{
    Clock(int id) : Block(id, "Clock") { out_count_ = 1; };
    virtual void juliaComputeOutputExpression(std::ostream &os, int port) override { os << "t"; }
};

class Constant: public Block 
{
public:
    Constant(int id);
    void check() override;
    
};

class Terminator: public Block 
{
public:
    Terminator(int id);
    void check() override;
    
};

class Integrator: public Block 
{
public:
    Integrator(int id);
    void check() override;
    virtual void pushDeps(std::vector<std::pair<int, int>> &deps) override {}
};

class Integrator2: public StatefullBlock 
{
public:
    Integrator2(int id, const char* state0);
    virtual int getOutputId(const char* portType) override;
    virtual void juliaEvoluteStateExpression(std::ostream &os) override;
};

class Trigonometry: public Block 
{
public:
    Trigonometry(int id);
    void check() override;
    
};

class Gain: public Block 
{
protected:
    const char* julia_k_;
public:
    Gain(int id, const char* julia_k);
    virtual void juliaComputeOutputExpression(std::ostream &os, int port) override;
};

class Sum: public Block 
{
public:
    Sum(int id);
    virtual void juliaComputeOutputExpression(std::ostream &os, int port) override;
};

class Product: public Block 
{
public:
    Product(int id);
    void check() override;
    
};

class Mux: public Block 
{
public:
    Mux(int id);
    void check() override;
    
};

class Demux: public Block 
{
public:
    Demux(int id);
    void check() override;
    
};