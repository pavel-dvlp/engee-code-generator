#pragma once
#include <memory>
#include <vector>
#include <string>
#include <utility>

const int BID_MULT = 100;

struct InputPortInfo {
    std::string type;
    int foreignBlockId;
    int foreignPortId;

    int foreignComplexId() const {
        return foreignBlockId * BID_MULT + foreignPortId;
    }
};

class Block {
protected:
    int id_;
    const char* type_;
    std::vector<InputPortInfo> inputs;
public:
    Block(int id, const char* type) : 
        id_(id), 
        type_(type) {}
    int id() { return id_; };
    const char* type() { return type_; };
    void printInfo();
    int addInput(const char* portType, int foreignBlockId, int foreignPortId);
    virtual int getOutputId(const char* portType) { return 0; }
    virtual void pushDeps(std::vector<std::pair<int, int>> &deps) {
        for (const auto& input: this->inputs) {
            deps.emplace_back(this->id() * BID_MULT, input.foreignComplexId());
        }
    };
    virtual void check() {};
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

class Clock: public Block 
{
public:
    Clock(int id);
    void check() override;
    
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