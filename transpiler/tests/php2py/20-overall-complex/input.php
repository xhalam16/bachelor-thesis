<?php

class MyException extends Exception
{
    public function customGetMessage(): string
    {
        return $this->message;
    }

    public function __construct(string $message)
    {
        $this->message = $message;
    }
}

class Product
{
    protected string $name;
    protected float $price;
    protected int $stock;

    public function __construct(string $name, float $price, int $stock)
    {
        $this->name = $name;
        $this->price = $price;
        $this->stock = $stock;
    }

    public function getName(): string
    {
        return $this->name;
    }

    public function getPrice(): float
    {
        return $this->price;
    }

    public function inStock(): bool
    {
        return $this->stock > 0;
    }

    public function reduceStock(): void
    {
        if ($this->stock > 0) {
            $this->stock--;
        }
    }
}

class User
{
    protected string $name;
    protected array $cart;


    private int $cartCount;

    public function __construct(string $name)
    {
        $this->name = $name;
        $this->cart = [];
        $this->cartCount = 0;
    }

    public function getName(): string
    {
        return $this->name;
    }

    public function addToCart(Product $product): void
    {
        $this->cart[$this->cartCount] = $product;
        $this->cartCount++;
    }

    public function getCart(): array
    {
        return $this->cart;
    }

    public function clearCart(): void
    {
        $this->cart = [];
    }
}


class Order
{
    protected User $user;
    protected array $products;
    protected float $total;

    public function __construct(User $user, array $products)
    {
        $this->user = $user;
        $this->products = $products;
        $this->total = 0.0;
    }

    public function process(): void
    {
        foreach ($this->products as $product) {
            $this->total += $product->getPrice();
            $product->reduceStock();
        }
    }

    public function getTotal(): float
    {
        return $this->total;
    }
}

function generateProducts(): array
{
    $p1 = new Product("Book", 12.5, 10);
    $p2 = new Product("Pen", 1.5, 50);
    $p3 = new Product("Bag", 30.0, 5);
    $products = [
        $p1,
        $p2,
        $p3
    ];
    return $products;
}

function findProductByName(array $products, string $name): ?Product
{
    foreach ($products as $product) {
        if ($product->getName() === $name) {
            return $product;
        }
    }
    return null;
}

function checkout(User $user): void
{
    $cart = $user->getCart();
    $count = count($cart);

    if ($count === 0) {
        echo "Cart is empty.\n";
        return;
    }

    $order = new Order($user, $cart);

    try {
        $order->process();
        echo "Order completed for " . $user->getName() . ". Total: " . strval($order->getTotal()) . "\n";
        $user->clearCart();
    } catch (MyException $e) {
        echo "Order failed: " . $e->customGetMessage() . "\n";
    } finally {
        echo "Checkout process finished.\n";
    }
}

// Main program
function main(): void
{
    $products = generateProducts();

    $user = new User("Alice");
    $names = ["Book", "Pen", "Pencil"];

    for ($i = 0; $i < count($names); $i++) {
        $name = $names[$i];
        $product = findProductByName($products, $name);
        if ($product !== null && $product->inStock()) {
            $user->addToCart($product);
        } else {
            echo "Product '$name' is not available.\n";
        }
    }

    checkout($user);
}

main();
