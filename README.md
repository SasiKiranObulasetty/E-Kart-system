# Online Shopping Platform
A console-based shopping system implemented in C++

## System Requirements
- C++ compiler with C++11 support or later
- Windows operating system (required for conio.h)
- File system access permissions
- Minimum 2MB storage space for data files

## Core Functionalities

### 1. User Management
- **Account Creation**: 
  - Register with name (letters only), phone (10 digits), email (requires @ and .), and password
  - Initial balance of 10,000 credited to new accounts
  - Automatic validation of all input fields
  - Prevention of duplicate usernames
- **Login System**: 
  - Secure password masking during input
  - Persistent sessions until logout
- **Profile Management**:
  - View and update personal information
  - Change password with automatic validation
  - Manage account balance (view/add funds)

### 2. Shopping Experience
- **Product Categories**:
  1. Grocery
     - Fruits (₹100/dozen)
     - Vegetables (₹50/kg)
     - Dairy (₹60/L)
     - Beverages (₹80/L)
     - Snacks (₹40/500g)
  2. Fashion
     - Men's/Women's Clothes (₹500-600)
     - Men's/Women's Footwear (₹750-800)
     - Men's/Women's Accessories (₹300-350)
  3. Appliances
     - Kitchen Appliances (₹1,500)
     - Home Appliances (₹2,000)
     - Large Appliances (₹5,000)
     - Small Appliances (₹800)

- **Shopping Cart Features**:
  - Add multiple items to cart
  - View cart with detailed pricing
  - Remove items from cart
  - Direct purchase option
  - Balance validation before purchase

### 3. Order Management
- Real-time order processing
- Complete order history
- Automatic balance updates
- Purchase confirmations

## Code Architecture

### Class Hierarchy
```
UserInterface (Abstract)
└── User
    
Category (Abstract)
├── Grocery
├── Fashion
└── Appliances

Item
Cart
```

### Data Management
- **File Structure**:
  - `all_users.txt`: Global user registry
  - `[username]_data.txt`: Individual user profiles
  - `[username]_cart.txt`: Active shopping carts
  - `[username]_ordered.txt`: Order histories

- **Data Persistence**:
  - Automatic saving after each transaction
  - Profile updates immediately persisted
  - Cart state maintained between sessions

## Program Flow

1. **Entry Point**
   - Login
   - Sign Up
   - Exit

2. **Main Menu** (Post-Login)
   - Add Order
   - View Cart
   - Purchase from Cart
   - Delete from Cart
   - View Orders
   - Manage Balance
   - Profile Settings
   - Logout

3. **Shopping Flow**
   - Select category
   - Choose subcategory
   - Select item
   - Choose action (Buy Now/Add to Cart)
   - Complete transaction

## Error Handling
- Input validation for all user data
- Balance sufficiency checks
- File operation error management
- Duplicate entry prevention
- Invalid selection handling
- Session management

