#ifndef I_DESCONTO_HPP
#define I_DESCONTO_HPP

class IDesconto {
public:
    virtual ~IDesconto() = default;
    virtual void aplicarDesconto() = 0;
};











#endif 








