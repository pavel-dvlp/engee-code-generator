#pragma once
#include <memory>
#include <vector>
#include <string>
#include <utility>
#include <iostream>

struct InputPortInfo {
    std::string type;
    int foreignBlockId;
    int foreignPortId;
};

class Block {
protected:
    int id_;
    int out_count_ = 0;
    bool has_state_ = false;
    const char* type_;
    std::vector<InputPortInfo> inputs;
    void printStateVar(std::ostream &os) { os << "Block_" << id_ << "_" << type_ << "_state"; }
    void printOutVar(std::ostream &os, int port) { os << "Block_" << id_ << "_" << type_ << "_out" << port; }
public:
    Block(int id, const char* type) : 
        id_(id), 
        type_(type) {};
    int id() { return id_; };
    const char* type() { return type_; };
    void printInfo();
    int addInput(const char* portType, int foreignBlockId, int foreignPortId);
    virtual int getOutputId(const char* portType) { return 0; }
    virtual void pushDeps(std::vector<std::pair<int, int>> &deps);
    virtual void check() {};

    virtual void juliaEvoluteStateExpression(std::ostream &os) {}
    virtual void juliaComputeOutputExpression(std::ostream &os, int port) {}

    virtual void juliaInitState(std::ostream &os) {};
    virtual void juliaComputeOutput(std::ostream &os);
    virtual void juliaEvoluteState(std::ostream &os);
};

class WorkspaceTo: public Block 
{
public:
    WorkspaceTo(int id);  
};

class WorkspaceFrom: public Block 
{
public:
    WorkspaceFrom(int id);  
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

class Integrator2: public Block 
{
public:
    Integrator2(int id);
    void check() override;
    virtual int getOutputId(const char* portType) override;
    virtual void pushDeps(std::vector<std::pair<int, int>> &deps) override {}
};

class Trigonometry: public Block 
{
public:
    Trigonometry(int id);
    void check() override;
    
};

class Gain: public Block 
{
public:
    Gain(int id);
    void check() override;
};

class Sum: public Block 
{
public:
    Sum(int id);
    void check() override;
    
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